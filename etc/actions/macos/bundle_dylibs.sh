#!/usr/bin/env bash
# Make a FreeFEM installation on macOS independent of Homebrew: the dynamic libraries of Homebrew used by its
# executables and libraries (the runtime of gfortran: libgfortran, libquadmath, libgcc_s, ...) are copied into a
# folder of the installation, and the references to them are changed to these copies (install_name_tool); the
# changed files are signed again (ad hoc signature, required on Apple Silicon).
#
# usage: bundle_dylibs.sh <installation folder> <folder of the copies>
#   <folder of the copies>: its final absolute path (the references are absolute), inside the installation
# exit code: 0 if no file of the installation refers to Homebrew any more, 1 otherwise (the references are listed)
# a reference can be changed only if the new path fits in the header of the file: link with
# -Wl,-headerpad_max_install_names (the run paths to Homebrew are removed first, which frees some room)

set -u
if [ $# -ne 2 ] || [ ! -d "$1" ]; then
  echo "usage: $0 <installation folder> <folder of the copies>" >&2
  exit 1
fi
root=$(cd "$1" && pwd)
mkdir -p "$2"
libdir=$(cd "$2" && pwd)
tmp=$(mktemp -d "${TMPDIR:-/tmp}/bundle-dylibs.XXXXXX")
trap 'rm -rf "$tmp"' EXIT

# a library of Homebrew (Apple Silicon: /opt/homebrew, Intel: /usr/local/opt, /usr/local/Cellar)
is_brew() {
  case $1 in /opt/homebrew/*|/usr/local/opt/*|/usr/local/Cellar/*) return 0 ;; esac
  return 1
}
# the Mach-O files of the installation (executables, *.dylib, *.so), not the symbolic links
macho_files() {
  find "$root" -type f \( -perm -u+x -o -name '*.dylib' -o -name '*.so' \) -print0 \
    | xargs -0 file | awk -F: '/Mach-O/ {sub(/ \(for architecture .*/, "", $1); print $1}' | sort -u
}
# install_name_tool without its warning on the signature (the changed files are signed again at the end)
int() { install_name_tool "$@" 2> "$tmp/err"; local rc=$?; grep -v 'invalidate the code signature' "$tmp/err" >&2; return $rc; }
# the libraries a file refers to (not its own id)
deps() { otool -L "$1" 2> /dev/null | awk 'NR > 1 {print $1}'; }
# the run paths of a file
rpaths() { otool -l "$1" 2> /dev/null | awk '/LC_RPATH/ {r = 1} r && /path / {print $2; r = 0}'; }
# copy of the library $1 of Homebrew into $libdir (the file, not the link); its own references @rpath/x and
# @loader_path/x (libgfortran -> @rpath/libquadmath, @rpath/libgcc_s) are the libraries next to it: copied too
copy_lib() {
  local d=$1 b dir e n
  b=$(basename "$d")
  [ -f "$libdir/$b" ] && return 0
  if [ ! -e "$d" ]; then echo "bundle_dylibs: $d does not exist" >&2; return 1; fi
  cp -L "$d" "$libdir/$b"
  chmod u+w "$libdir/$b"
  int -id "$libdir/$b" "$libdir/$b"
  echo "$libdir/$b" >> "$tmp/changed"
  echo "copy   $d -> $libdir/$b"
  dir=$(dirname "$d")
  for e in $(deps "$libdir/$b"); do
    case $e in
      @rpath/*|@loader_path/*)
        n=$(basename "$e")
        if [ -e "$dir/$n" ]; then
          copy_lib "$dir/$n"
          int -change "$e" "$libdir/$n" "$libdir/$b" || echo "bundle_dylibs: cannot change $e in $libdir/$b" >&2
        fi ;;
    esac
  done
  new=1
}

: > "$tmp/changed"
pass=0
while :; do
  pass=$((pass + 1))
  macho_files > "$tmp/files"
  new=0
  while IFS= read -r f; do
    chmod u+w "$f"
    for p in $(rpaths "$f"); do             # the run paths to Homebrew: removed
      if is_brew "$p/"; then int -delete_rpath "$p" "$f" && echo "$f" >> "$tmp/changed"; fi
    done
    for d in $(deps "$f"); do
      is_brew "$d" || continue
      b=$(basename "$d")
      copy_lib "$d" || continue
      if int -change "$d" "$libdir/$b" "$f"; then
        echo "$f" >> "$tmp/changed"
      else
        echo "bundle_dylibs: cannot change $d in $f" >&2
      fi
    done
  done < "$tmp/files"
  # the copies may use other libraries of Homebrew: another pass
  [ $new -eq 1 ] && [ $pass -lt 10 ] || break
done

# the changed files: signed again (install_name_tool makes the signature invalid)
sort -u "$tmp/changed" | while IFS= read -r f; do
  codesign --force -s - "$f" 2> /dev/null || echo "bundle_dylibs: codesign failed for $f" >&2
done
echo "bundle_dylibs: $(sort -u "$tmp/changed" | wc -l | tr -d ' ') files changed, $(ls "$libdir" | wc -l | tr -d ' ') libraries in $libdir"

# check: no reference to Homebrew left (libraries and run paths)
macho_files | while IFS= read -r f; do
  for d in $(deps "$f"); do
    if is_brew "$d"; then echo "LEFT: $f -> $d"; fi
  done
  for p in $(rpaths "$f"); do
    if is_brew "$p/"; then echo "LEFT (rpath): $f -> $p"; fi
  done
done > "$tmp/left"
if [ -s "$tmp/left" ]; then
  cat "$tmp/left"
  echo "bundle_dylibs: $(wc -l < "$tmp/left" | tr -d ' ') references to Homebrew left" >&2
  exit 1
fi
echo "bundle_dylibs: no reference to Homebrew left"
