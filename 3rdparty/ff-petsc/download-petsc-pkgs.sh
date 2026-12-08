#!/usr/bin/env bash
# Download the external packages of PETSc (and those of SLEPc) into ~/.petsc_pkg, before the configure of PETSc.
# When ~/.petsc_pkg exists, the Makefile gives --with-packages-download-dir=~/.petsc_pkg to PETSc and SLEPc: they
# take the archives in this folder and do not use the network any more (a missing archive stops their configure).
#
# The list of packages comes from PETSc itself: its configure, run with the same options and an empty download
# folder, prints the requested packages and their URLs, then stops (exit code 10, in less than 1 s). The packages
# of SLEPc (e.g. ARPACK, from --download-slepc-configure-arguments) are read in the SLEPc archive.
# Each package is tried on all its URLs (those of PETSc, then the mirrors of mirror_urls), with several attempts
# for each URL; an archive is kept only if it can be read by tar.
# A package given with its URL (--download-X=https://..., e.g. the patched MUMPS of FreeFEM on Windows) is downloaded
# from this URL only, and saved under the name PETSc looks for: with the download folder, PETSc replaces
# --download-X=<URL> by the archive it finds there.
#
# usage: download-petsc-pkgs.sh <PETSc source folder> <PETSc configure options...>
#   (make petsc-pkgs gives the options of the real and of the complex configure)
# environment: PETSC_PKG_DIR (download folder, ~/.petsc_pkg by default), PYTHON (python3 by default)
# exit code: 0 if all the archives are in the download folder, 1 otherwise (the missing ones are listed)

set -u
if [ $# -lt 1 ] || [ ! -f "$1/configure" ]; then
  echo "usage: $0 <PETSc source folder> <PETSc configure options...>" >&2
  exit 1
fi
srcdir=$(cd "$1" && pwd)
shift
pkgdir=${PETSC_PKG_DIR:-$HOME/.petsc_pkg}
python=${PYTHON:-python3}
mkdir -p "$pkgdir"
pkgdir=$(cd "$pkgdir" && pwd)
tmp=$(mktemp -d "${TMPDIR:-/tmp}/petsc-pkgs.XXXXXX")
trap 'rm -rf "$tmp"' EXIT
mkdir -p "$tmp/empty"

# only the --download-* options: the list of PETSc depends on them only, and the other options may be checked
# when they are read (e.g. --with-blaslapack-dir=<real install> of the complex configure: a nonexistent folder
# before the build of the real version stops the configure);
# the SLEPc packages (--download-X inside --download-slepc-configure-arguments) are kept apart
args=()
slepc_pkgs=""
: > "$tmp/explicit.txt"
for a in "$@"; do
  case $a in
    --download-slepc-configure-arguments=*)
      for b in ${a#--download-slepc-configure-arguments=}; do
        case $b in --download-*) slepc_pkgs="$slepc_pkgs ${b#--download-}" ;; esac
      done ;;
    --download-*=http://*|--download-*=https://*)
      b=${a#--download-}
      echo "${b%%=*} ${b#*=}" >> "$tmp/explicit.txt"
      args+=("$a") ;;
    --download-*) args+=("$a") ;;
  esac
done
if [ ${#args[@]} -eq 0 ]; then
  echo "download-petsc-pkgs: no --download-* option, nothing to download"
  exit 0
fi

# 1. the list of PETSc: "name ['git clone URL', 'URL', ...]" for each package missing in the empty folder
(cd "$srcdir" && "$python" ./configure "${args[@]}" --with-packages-download-dir="$tmp/empty" \
                 PETSC_ARCH=ff-pkg-list) > "$tmp/list.txt" 2>&1
rc=$?
rm -rf "$srcdir/ff-pkg-list"
if [ $rc -ne 10 ]; then
  echo "download-petsc-pkgs: the configure of PETSc did not give the list of packages (exit code $rc):" >&2
  cat "$tmp/list.txt" >&2
  exit 1
fi

# 2. for each package: the archive name looked for by PETSc (name-FILENAME of its first tarball URL) and the URLs
#    to try (the tarball URLs of PETSc, then mirrors); git URLs are skipped (an archive is needed)
"$python" - "$tmp/list.txt" "$tmp/explicit.txt" > "$tmp/todo.txt" <<'EOF'
import ast, os, re, sys

def mirror_urls(url):
    # other places with the same archive
    extra = []
    m = re.match(r'https://codeberg\.org/TetGen/TetGen/archive/(v[0-9.]+)\.tar\.gz$', url)
    if m:
        extra.append('https://github.com/TetGen/TetGen/archive/refs/tags/' + m.group(1) + '.tar.gz')
    m = re.match(r'https://(ftp\.gnu\.org|mirrors\.kernel\.org)/gnu/(.*)$', url)
    if m:
        for host in ('ftp.gnu.org', 'mirrors.kernel.org', 'ftpmirror.gnu.org'):
            if host != m.group(1):
                extra.append('https://' + host + '/gnu/' + m.group(2))
    return extra

# the packages given with their URL on the command line: this URL only
explicit = dict(l.split(None, 1) for l in open(sys.argv[2]).read().split('\n') if l.strip())
explicit = {k: v.strip() for k, v in explicit.items()}

for line in open(sys.argv[1]):
    m = re.match(r'^(\S+) (\[.*\])\s*$', line)
    if not m:
        continue
    name, urls = m.group(1), ast.literal_eval(m.group(2))
    tarballs = [u for u in urls if not u.startswith('git clone') and not u.startswith('hg clone')]
    if not tarballs:
        print('ERROR', name, 'no tarball URL in', urls)
        continue
    if name in explicit:
        todo = [explicit[name]]
    else:
        todo = list(tarballs)
        for u in tarballs:
            todo += [e for e in mirror_urls(u) if e not in todo]
    print(name, name + '-' + os.path.basename(tarballs[0]), ' '.join(todo))
EOF

# download $2... into $pkgdir/$1 (first URL which gives an archive readable by tar)
fetch() {
  target=$1
  shift
  if [ -f "$pkgdir/$target" ] && tar tzf "$pkgdir/$target" > /dev/null 2>&1; then
    echo "  $target: already there"
    return 0
  fi
  for url in "$@"; do
    for attempt in 1 2 3; do
      rm -f "$tmp/part"
      if curl -fsSL --connect-timeout 30 --max-time 1200 -o "$tmp/part" "$url" \
         && tar tzf "$tmp/part" > /dev/null 2>&1; then
        mv "$tmp/part" "$pkgdir/$target"
        echo "  $target: downloaded from $url"
        return 0
      fi
      echo "  $target: attempt $attempt failed with $url"
      sleep $((5*attempt))
    done
  done
  return 1
}

failed=""
echo "download-petsc-pkgs: PETSc packages into $pkgdir"
while read -r name target urls; do
  if [ "$name" = ERROR ]; then
    failed="$failed $target"
    echo "  $target: $urls"
    continue
  fi
  # shellcheck disable=SC2086
  fetch "$target" $urls || failed="$failed $name"
  if [ "$name" = slepc ] && [ -n "$slepc_pkgs" ] && [ -f "$pkgdir/$target" ]; then
    cp "$pkgdir/$target" "$tmp/slepc.tar.gz"
  fi
done < "$tmp/todo.txt"

# 3. the SLEPc packages: archive name and URL read in config/packages/<package>.py of the SLEPc archive
if [ -n "$slepc_pkgs" ]; then
  echo "download-petsc-pkgs: SLEPc packages ($slepc_pkgs ) into $pkgdir"
  if [ ! -f "$tmp/slepc.tar.gz" ]; then
    echo "  the SLEPc archive is missing: its packages cannot be listed"
    failed="$failed$slepc_pkgs"
  else
    mkdir -p "$tmp/slepc"
    # archive name and URL of a SLEPc package: "self.<key> = 'a'+obj+'b'..." with obj = version (or gitcommit)
    cat > "$tmp/slepc_pkg.py" <<'EOF'
import re, sys
src = open(sys.argv[1]).read()
def value(key):
    # value of "self.<key> = 'a'+obj+'b'..." with obj = version (or gitcommit)
    m = re.search(r'^\s*self\.' + key + r'\s*=\s*(.+?)\s*$', src, re.M)
    if not m:
        return None
    out = ''
    for tok in m.group(1).split('+'):
        tok = tok.strip()
        if tok == 'obj':
            out += obj
        elif len(tok) >= 2 and tok[0] == tok[-1] and tok[0] in '\'"':
            out += tok[1:-1]
        else:
            return None
    return out
obj = value('version') or value('gitcommit')
url, archive = value('url'), value('archive')
if obj and url and archive:
    print(archive, url)
EOF
    tar xzf "$tmp/slepc.tar.gz" -C "$tmp/slepc" --strip-components 1
    for p in $slepc_pkgs; do
      line=$("$python" "$tmp/slepc_pkg.py" "$tmp/slepc/config/packages/$p.py")
      # shellcheck disable=SC2086
      if [ -z "$line" ]; then
        echo "  $p: URL not found in config/packages/$p.py of SLEPc"
        failed="$failed $p"
      else
        fetch $line || failed="$failed $p"
      fi
    done
  fi
fi

if [ -n "$failed" ]; then
  echo "download-petsc-pkgs: FAILED for:$failed" >&2
  exit 1
fi
echo "download-petsc-pkgs: all the packages are in $pkgdir"
