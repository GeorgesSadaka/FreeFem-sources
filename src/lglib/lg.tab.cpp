/* A Bison parser, made by GNU Bison 2.3.  */

/* Skeleton implementation for Bison's Yacc-like parsers in C

   Copyright (C) 1984, 1989, 1990, 2000, 2001, 2002, 2003, 2004, 2005, 2006
   Free Software Foundation, Inc.

   This program is free software; you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation; either version 2, or (at your option)
   any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program; if not, write to the Free Software
   Foundation, Inc., 51 Franklin Street, Fifth Floor,
   Boston, MA 02110-1301, USA.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output.  */
#define YYBISON 1

/* Bison version.  */
#define YYBISON_VERSION "2.3"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Using locations.  */
#define YYLSP_NEEDED 0

/* Substitute the variable and function names.  */
#define yyparse lgparse
#define yylex   lglex
#define yyerror lgerror
#define yylval  lglval
#define yychar  lgchar
#define yydebug lgdebug
#define yynerrs lgnerrs


/* Tokens.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
   /* Put the tokens into the symbol table, so that GDB and other debuggers
      know about them.  */
   enum yytokentype {
     IF = 258,
     ELSE = 259,
     SET = 260,
     GTGT = 261,
     LTLT = 262,
     OR = 263,
     AND = 264,
     NE = 265,
     EQ = 266,
     GE = 267,
     LE = 268,
     DOTSLASH = 269,
     DOTSTAR = 270,
     MOINSMOINS = 271,
     PLUSPLUS = 272,
     UNARY = 273,
     LNUM = 274,
     DNUM = 275,
     CNUM = 276,
     ID = 277,
     FESPACEID = 278,
     IDPARAM = 279,
     STRING = 280,
     ENDOFFILE = 281,
     INCLUDE = 282,
     LOAD = 283,
     BIDON = 284,
     FOR = 285,
     WHILE = 286,
     BREAK = 287,
     CONTINUE = 288,
     RETURN = 289,
     TRY = 290,
     CATCH = 291,
     THROW = 292,
     TYPE = 293,
     FUNCTION = 294,
     FESPACE = 295,
     FESPACE1 = 296,
     FESPACE3 = 297,
     FESPACED3 = 298,
     FESPACES = 299,
     FESPACEDS = 300,
     FESPACED2 = 301,
     FESPACEL = 302,
     FESPACEDL = 303,
     VGFESPACE = 304,
     GFESPACE = 305,
     PLUSEQ = 306,
     MOINSEQ = 307,
     MULEQ = 308,
     DIVEQ = 309,
     DOTMULEQ = 310,
     DOTDIVEQ = 311,
     ARROW = 312,
     BORDER = 313,
     SOLVE = 314
   };
#endif
/* Tokens.  */
#define IF 258
#define ELSE 259
#define SET 260
#define GTGT 261
#define LTLT 262
#define OR 263
#define AND 264
#define NE 265
#define EQ 266
#define GE 267
#define LE 268
#define DOTSLASH 269
#define DOTSTAR 270
#define MOINSMOINS 271
#define PLUSPLUS 272
#define UNARY 273
#define LNUM 274
#define DNUM 275
#define CNUM 276
#define ID 277
#define FESPACEID 278
#define IDPARAM 279
#define STRING 280
#define ENDOFFILE 281
#define INCLUDE 282
#define LOAD 283
#define BIDON 284
#define FOR 285
#define WHILE 286
#define BREAK 287
#define CONTINUE 288
#define RETURN 289
#define TRY 290
#define CATCH 291
#define THROW 292
#define TYPE 293
#define FUNCTION 294
#define FESPACE 295
#define FESPACE1 296
#define FESPACE3 297
#define FESPACED3 298
#define FESPACES 299
#define FESPACEDS 300
#define FESPACED2 301
#define FESPACEL 302
#define FESPACEDL 303
#define VGFESPACE 304
#define GFESPACE 305
#define PLUSEQ 306
#define MOINSEQ 307
#define MULEQ 308
#define DIVEQ 309
#define DOTMULEQ 310
#define DOTDIVEQ 311
#define ARROW 312
#define BORDER 313
#define SOLVE 314




/* Copy the first part of user declarations.  */
#line 3 "lg.ypp"

    // -*- Mode : c++ -*-
    //
    // SUMMARY  :
    // USAGE    :
    // ORG      :
    // AUTHOR   : Frederic Hecht
    // E-MAIL   : hecht@ann.jussieu.fr
    //

    /*

     This file is part of Freefem++

     Freefem++ is free software; you can redistribute it and/or modify
     it under the terms of the GNU Lesser General Public License as published by
     the Free Software Foundation; either version 2.1 of the License, or
     (at your option) any later version.

     Freefem++  is distributed in the hope that it will be useful,
     but WITHOUT ANY WARRANTY; without even the implied warranty of
     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
     GNU Lesser General Public License for more details.

     You should have received a copy of the GNU Lesser General Public License
     along with Freefem++; if not, write to the Free Software
     Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
     */
/*
  bug of clang if optimisation !!!!!
*/
#ifdef   __clang__
#pragma clang optimize off
#endif

#include <config.h>
#include <iostream>
#include  <complex>
#include <string>
  // for reset cout,cin  in windows  dll
#ifdef _WIN32
#include <ext/stdio_filebuf.h>
#include <iostream>
#include <cstdio>
#endif

#include "error.hpp"
class Iden;
#include "strversionnumber.hpp"
#include "InitFunct.hpp"
#ifdef __MWERKS__
#ifdef __INTEL__
#include <malloc.h>
#else
#include <alloca.h>
#endif
#endif
#include "RNM.hpp"

#include "AFunction.hpp"
//  to reserve space to graphical pointer function
#include "rgraph.hpp"
#include "fem.hpp"
#include "FESpacen.hpp"
#include "FESpace.hpp"
#include "MeshPoint.hpp"

#include "lgfem.hpp"
#include "lex.hpp"
#include "environment.hpp"
extern long storageused();
    extern FILE *ThePlotStream;
    extern KN<String> *pkarg;

class Routine;
bool load(string s);

 template <class R,int d> class FE;
 template <class R,int d,int i> class FE_;

extern mylex *zzzfff;
// modif FH for window to have 1 dll  for mpi and none mpi ..
extern  void (*initparallele)(int &, char **&);
extern  void (*init_lgparallele)();
// extern  void (*end_parallele)();
//
#ifdef HAVE_LIBARPACK
  void init_eigenvalue();
#endif

  aType dcltype;
const int nbembtype=10;
aType rettype[nbembtype];
Block * routineinblock[nbembtype]; // Add FH july 2005 pb clean on return
int kkembtype=-1;
int inloopcount=0;

/// <<currentblock>> Block class from [[file:../fflib/AFunction.hpp::Block]]

Block *currentblock;

// Add FH july 2005
//  problem clean variable after break,continue and return.
const int sizeStackOfLoop=100;
Block * StackOfLoop[sizeStackOfLoop];
// end ADD
double CPUcompileInit =0;
//class pfes;
C_F0  fespacetype;
bool fespacecomplex;
int fespacedim;
extern int UnShowAlloc;
int ShowAlloc(const char *s,size_t &);
// <<yylex>> Connection from grammar to lexer object zzzfff [[file:../fflib/lex.hpp::zzzfff]] of class mylex
// [[file:../fflib/lex.hpp::class mylex]]. Method mylex::scan() is implemented at [[file:../fflib/lex.cpp::mylex_scan]]


inline int yylex()  {return zzzfff->scan();}
inline int lineno() {return zzzfff->lineno();}

extern bool withrgraphique;

/// <<fingraphique>>

inline void fingraphique()
 { if(withrgraphique)
   { withrgraphique=false;
    rattente(1);
    closegraphique();
  }}

void lgerror (const char* s) ;


 // mpi ptr to function ...
void (*initparallele)(int &argc, char **& argv)=0 ;
void (*init_lgparallele)()=0;
//void (*end_parallele)()=0;

// Add dec 2014
#include <vector>
typedef void (*AtEnd)();
vector<AtEnd> AtFFEnd;
void ff_finalize()
{
    for (vector<AtEnd>::const_reverse_iterator i=AtFFEnd.rbegin(); i !=AtFFEnd.rend(); ++ i)
    (**i)();
    AtFFEnd.clear();
}
void ff_atend(AtEnd f)
{
    AtFFEnd.push_back(f);
}

#include <csignal>
void signalCPUHandler( int signum ) {
    ff_finalize();
    std::cout << "Cputime limit exceeded:  (" << signum << ") received.\n";

    exit(24);
}

// Ctrl-C: unlike signalCPUHandler above, do NOT terminate -- just record the
// request. ListOfInst::operator() (AFunction2.cpp) polls ff_ctrlCRequested
// once per statement and, when set, opens the same debug console pause()
// uses (RunPauseConsole), so Ctrl-C halts the running script exactly like
// hitting a pause() at the current line. Only touches a volatile int, so
// it stays safe to run as a signal handler.
void signalInterruptHandler( int signum ) {
#ifdef _WIN32
    // The Windows C runtime resets a SIGINT handler to SIG_DFL each time it
    // fires (and runs it on a separate console-control thread), so re-arm it
    // or the *second* Ctrl-C would terminate the process.
    signal(SIGINT, signalInterruptHandler);
#endif
    ff_ctrlCRequested = 1;
}

// After an execution error of the script: Ctrl-C ends the process again (SIGINT, and SIGUSR1, the Ctrl-C relayed
// by ff-mpirun), as before the debug console, and closes the window of ffglut of this process (it ignores SIGINT:
// it stayed open, and the process waited for it). In parallel, the other processes are often blocked in a collective
// operation and the console can not open: the Ctrl-C ends this process, and mpirun ends the whole run. Not for an
// error of a statement typed in the debug console (the console stays).
#ifndef _WIN32
static volatile int ffGlutPidAfterError = 0;// the ffglut of this process, found when the error occurs
static void ffCtrlCAfterErrorHandler(int sig) {
    if (ffGlutPidAfterError > 0) kill(ffGlutPidAfterError, SIGTERM);// kill, signal, raise: async-signal-safe
    signal(sig, SIG_DFL);
    raise(sig);
}
#endif
static void ffCtrlCAfterError() {
#ifndef _WIN32
    ffGlutPidAfterError = ff_ffglutPid > 0 ? ff_ffglutPid : (ThePlotStream ? ffFindFfglutPid() : 0);
    signal(SIGINT, ffCtrlCAfterErrorHandler);
    signal(SIGUSR1, ffCtrlCAfterErrorHandler);
#else
    signal(SIGINT, SIG_DFL);
#endif
}



/* Enabling traces.  */
#ifndef YYDEBUG
# define YYDEBUG 1
#endif

/* Enabling verbose error messages.  */
#ifdef YYERROR_VERBOSE
# undef YYERROR_VERBOSE
# define YYERROR_VERBOSE 1
#else
# define YYERROR_VERBOSE 0
#endif

/* Enabling the token table.  */
#ifndef YYTOKEN_TABLE
# define YYTOKEN_TABLE 0
#endif

#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
typedef union YYSTYPE
#line 209 "lg.ypp"
{
 double dnum;

 /* <<YYSTYPE_lnum>> */
 long   lnum;// to read long long number !!!! FH dec 2022

 /* <<YYSTYPE_str>> */
 char * str;
 char oper[8];

 /* <<YYSTYPE_cexp>> [[file:../fflib/AFunction.hpp::CC_F0]] */
 CC_F0 cexp;

 Routine   *routine;

 /* <<YYSTYPE_args>> [[file:~/ff/src/fflib/AFunction.hpp::AC_F0]] */
 AC_F0 args;

 /* <<YYSTYPE_type>> refers to [[file:~/ff/src/fflib/AnyType.hpp::aType]] */
 aType type;

 /* <<YYSTYPE_cinst>> refers to [[file:~/ff/src/fflib/AFunction.hpp::CListOfInst]] */
 CListOfInst cinst;

 Block * block;

 /* <<YYSTYPE_clist_id>> [[file:~/ff/src/fflib/AFunction.hpp::ListOfId]] */
 ListOfId *clist_id;

/* ListCatch * clist_Catchs;*/

 vectorOfInst * endb;
}
/* Line 193 of yacc.c.  */
#line 459 "lg.tab.cpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 472 "lg.tab.cpp"

#ifdef short
# undef short
#endif

#ifdef YYTYPE_UINT8
typedef YYTYPE_UINT8 yytype_uint8;
#else
typedef unsigned char yytype_uint8;
#endif

#ifdef YYTYPE_INT8
typedef YYTYPE_INT8 yytype_int8;
#elif (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
typedef signed char yytype_int8;
#else
typedef short int yytype_int8;
#endif

#ifdef YYTYPE_UINT16
typedef YYTYPE_UINT16 yytype_uint16;
#else
typedef unsigned short int yytype_uint16;
#endif

#ifdef YYTYPE_INT16
typedef YYTYPE_INT16 yytype_int16;
#else
typedef short int yytype_int16;
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif ! defined YYSIZE_T && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned int
# endif
#endif

#define YYSIZE_MAXIMUM ((YYSIZE_T) -1)

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(msgid) dgettext ("bison-runtime", msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(msgid) msgid
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YYUSE(e) ((void) (e))
#else
# define YYUSE(e) /* empty */
#endif

/* Identity function, used to suppress warnings about constant conditions.  */
#ifndef lint
# define YYID(n) (n)
#else
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static int
YYID (int i)
#else
static int
YYID (i)
    int i;
#endif
{
  return i;
}
#endif

#if ! defined yyoverflow || YYERROR_VERBOSE

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#     ifndef _STDLIB_H
#      define _STDLIB_H 1
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's `empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (YYID (0))
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined _STDLIB_H \
       && ! ((defined YYMALLOC || defined malloc) \
	     && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef _STDLIB_H
#    define _STDLIB_H 1
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined _STDLIB_H && (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* ! defined yyoverflow || YYERROR_VERBOSE */


#if (! defined yyoverflow \
     && (! defined __cplusplus \
	 || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yytype_int16 yyss;
  YYSTYPE yyvs;
  };

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (sizeof (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (sizeof (yytype_int16) + sizeof (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

/* Copy COUNT objects from FROM to TO.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(To, From, Count) \
      __builtin_memcpy (To, From, (Count) * sizeof (*(From)))
#  else
#   define YYCOPY(To, From, Count)		\
      do					\
	{					\
	  YYSIZE_T yyi;				\
	  for (yyi = 0; yyi < (Count); yyi++)	\
	    (To)[yyi] = (From)[yyi];		\
	}					\
      while (YYID (0))
#  endif
# endif

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack)					\
    do									\
      {									\
	YYSIZE_T yynewbytes;						\
	YYCOPY (&yyptr->Stack, Stack, yysize);				\
	Stack = &yyptr->Stack;						\
	yynewbytes = yystacksize * sizeof (*Stack) + YYSTACK_GAP_MAXIMUM; \
	yyptr += yynewbytes / sizeof (*yyptr);				\
      }									\
    while (YYID (0))

#endif

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  130
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   2120

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  85
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  50
/* YYNRULES -- Number of rules.  */
#define YYNRULES  304
/* YYNRULES -- Number of states.  */
#define YYNSTATES  583

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   314

#define YYTRANSLATE(YYX)						\
  ((unsigned int) (YYX) <= YYMAXUTOK ? yytranslate[YYX] : YYUNDEFTOK)

/* YYTRANSLATE[YYLEX] -- Bison symbol number corresponding to YYLEX.  */
static const yytype_uint8 yytranslate[] =
{
       0,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    27,     2,     2,     2,    24,    12,    32,
      34,    37,    22,    20,     5,    21,    36,    23,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,    83,    80,
      16,     6,    17,    84,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    35,     2,    38,    31,    33,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    81,    10,    82,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     1,     2,     3,     4,
       7,     8,     9,    11,    13,    14,    15,    18,    19,    25,
      26,    28,    29,    30,    39,    40,    41,    42,    43,    44,
      45,    46,    47,    48,    49,    50,    51,    52,    53,    54,
      55,    56,    57,    58,    59,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    76,    77,    78,    79
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     6,     8,    10,    13,    14,    16,    20,
      23,    27,    30,    34,    37,    41,    44,    48,    51,    54,
      58,    62,    65,    69,    72,    76,    79,    83,    87,    93,
      98,   102,   108,   115,   123,   130,   136,   141,   147,   152,
     158,   163,   169,   174,   180,   185,   191,   193,   197,   199,
     201,   203,   205,   207,   209,   211,   213,   215,   217,   219,
     223,   228,   232,   234,   237,   240,   243,   246,   249,   251,
     253,   255,   257,   259,   262,   265,   267,   269,   272,   274,
     277,   279,   283,   287,   289,   294,   302,   309,   319,   324,
     332,   342,   344,   349,   353,   357,   364,   370,   375,   382,
     384,   386,   388,   390,   392,   394,   396,   398,   400,   402,
     404,   406,   411,   413,   417,   419,   423,   426,   432,   437,
     441,   443,   447,   448,   453,   457,   460,   466,   467,   478,
     479,   489,   491,   493,   495,   497,   498,   502,   504,   506,
     510,   516,   518,   521,   524,   530,   533,   535,   536,   545,
     555,   565,   571,   577,   585,   589,   593,   600,   603,   606,
     610,   618,   626,   636,   639,   641,   645,   647,   649,   651,
     653,   655,   657,   661,   665,   669,   673,   677,   681,   685,
     687,   693,   697,   703,   705,   709,   713,   717,   721,   725,
     729,   733,   737,   741,   745,   749,   753,   757,   761,   765,
     769,   773,   777,   781,   783,   785,   789,   795,   799,   800,
     802,   804,   806,   808,   810,   812,   814,   816,   818,   820,
     824,   826,   830,   834,   838,   842,   846,   850,   854,   858,
     862,   866,   870,   876,   878,   882,   884,   886,   888,   890,
     892,   894,   896,   898,   900,   904,   908,   912,   916,   920,
     924,   928,   932,   936,   940,   944,   948,   952,   956,   960,
     964,   968,   972,   974,   977,   979,   983,   987,   989,   992,
     994,   996,   998,  1000,  1002,  1007,  1012,  1019,  1023,  1027,
    1031,  1036,  1040,  1045,  1049,  1054,  1058,  1063,  1067,  1072,
    1076,  1080,  1085,  1090,  1094,  1099,  1103,  1108,  1111,  1114,
    1119,  1124,  1128,  1132,  1136
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
      86,     0,    -1,    87,    46,    -1,    88,    -1,   116,    -1,
      88,   116,    -1,    -1,    91,    -1,    91,     6,   123,    -1,
      60,    91,    -1,    60,    12,    91,    -1,    62,    91,    -1,
      62,    12,    91,    -1,    63,    91,    -1,    63,    12,    91,
      -1,    64,    91,    -1,    64,    12,    91,    -1,    65,    91,
      -1,    66,    91,    -1,    65,    12,    91,    -1,    66,    12,
      91,    -1,    67,    91,    -1,    67,    12,    91,    -1,    68,
      91,    -1,    68,    12,    91,    -1,    94,    91,    -1,    94,
      12,    91,    -1,    35,    89,    38,    -1,    16,    35,    89,
      38,    17,    -1,    16,    35,    89,    38,    -1,    89,     5,
      91,    -1,    89,     5,    35,    89,    38,    -1,    89,     5,
      35,    89,    38,    17,    -1,    89,     5,    16,    35,    89,
      38,    17,    -1,    89,     5,    16,    35,    89,    38,    -1,
      89,     5,    91,     6,   123,    -1,    89,     5,    60,    91,
      -1,    89,     5,    60,    12,    91,    -1,    89,     5,    62,
      91,    -1,    89,     5,    62,    12,    91,    -1,    89,     5,
      64,    91,    -1,    89,     5,    64,    12,    91,    -1,    89,
       5,    67,    91,    -1,    89,     5,    67,    12,    91,    -1,
      89,     5,    94,    91,    -1,    89,     5,    94,    12,    91,
      -1,    91,    -1,    90,     5,    91,    -1,    42,    -1,    60,
      -1,    62,    -1,    64,    -1,    67,    -1,    61,    -1,    65,
      -1,    63,    -1,    68,    -1,    66,    -1,    91,    -1,    91,
       6,   123,    -1,    91,    34,    93,    37,    -1,    92,     5,
      92,    -1,   124,    -1,    60,    91,    -1,    61,    91,    -1,
      62,    91,    -1,    64,    91,    -1,    67,    91,    -1,    60,
      -1,    61,    -1,    62,    -1,    64,    -1,    67,    -1,    65,
      91,    -1,    66,    91,    -1,    65,    -1,    66,    -1,    63,
      91,    -1,    63,    -1,    68,    91,    -1,    68,    -1,    91,
       6,   124,    -1,    93,     5,    93,    -1,    58,    -1,    58,
      35,    58,    38,    -1,    58,    35,    58,    38,    35,    58,
      38,    -1,    58,    35,    58,     5,    58,    38,    -1,    58,
      35,    58,     5,    58,    38,    35,    58,    38,    -1,    58,
      16,    58,    17,    -1,    58,    16,    58,    17,    35,    58,
      38,    -1,    58,    16,    58,    17,    35,    58,     5,    58,
      38,    -1,    91,    -1,    91,    35,   124,    38,    -1,    91,
       6,   124,    -1,    35,    90,    38,    -1,    35,    90,    38,
      35,   124,    38,    -1,    35,    90,    38,     6,   124,    -1,
      91,    34,   124,    37,    -1,    35,    90,    38,    34,   124,
      37,    -1,    60,    -1,    61,    -1,    62,    -1,    64,    -1,
      67,    -1,    69,    -1,    70,    -1,    65,    -1,    66,    -1,
      63,    -1,    68,    -1,    97,    -1,    97,    16,    58,    17,
      -1,    96,    -1,    99,     5,    96,    -1,    95,    -1,   100,
       5,    95,    -1,    98,   100,    -1,    98,    35,    58,    38,
      99,    -1,    91,    34,    93,    37,    -1,    91,     6,    93,
      -1,   102,    -1,   103,     5,   102,    -1,    -1,    94,   105,
      92,    80,    -1,    43,   103,    80,    -1,   101,    80,    -1,
      59,    91,     6,   121,    80,    -1,    -1,    59,    94,    91,
      34,    89,    37,   106,    81,    88,    82,    -1,    -1,    59,
      91,    34,    89,    37,   107,     6,   123,    80,    -1,    81,
      -1,    82,    -1,    50,    -1,    51,    -1,    -1,    94,   113,
      92,    -1,    55,    -1,    91,    -1,    91,     5,    91,    -1,
      91,     5,    91,     5,    91,    -1,    80,    -1,    47,    45,
      -1,    48,    45,    -1,   114,    81,    88,    82,   118,    -1,
     121,    80,    -1,   104,    -1,    -1,   110,    35,   115,    83,
     134,    38,   117,   116,    -1,   110,    34,   121,    80,   121,
      80,   121,    37,   116,    -1,   110,    34,   112,    80,   121,
      80,   121,    37,   116,    -1,   111,    34,   121,    37,   116,
      -1,     3,    34,   121,    37,   116,    -1,     3,    34,   121,
      37,   116,     4,   116,    -1,   108,    88,   109,    -1,    78,
      91,   120,    -1,    78,    91,    35,   129,    38,    80,    -1,
      52,    80,    -1,    53,    80,    -1,    54,   121,    80,    -1,
      56,    34,    36,    36,    36,    37,   116,    -1,    34,    91,
       6,   121,     5,   121,    37,    -1,    34,    91,     6,   121,
       5,   121,    80,    91,    37,    -1,   119,   116,    -1,   123,
      -1,   121,     5,   121,    -1,    21,    -1,    20,    -1,    27,
      -1,    29,    -1,    28,    -1,   124,    -1,   124,     6,   123,
      -1,   124,    71,   123,    -1,   124,    72,   123,    -1,   124,
      73,   123,    -1,   124,    74,   123,    -1,   124,    75,   123,
      -1,   124,    76,   123,    -1,   125,    -1,   125,    84,   125,
      83,   125,    -1,   125,    83,   125,    -1,   125,    83,   125,
      83,   125,    -1,   131,    -1,   125,    22,   125,    -1,   125,
      26,   125,    -1,   125,    25,   125,    -1,   125,    23,   125,
      -1,   125,    24,   125,    -1,   125,    20,   125,    -1,   125,
      21,   125,    -1,   125,     9,   125,    -1,   125,     8,   125,
      -1,   125,    12,   125,    -1,   125,    13,   125,    -1,   125,
      10,   125,    -1,   125,    11,   125,    -1,   125,    16,   125,
      -1,   125,    19,   125,    -1,   125,    17,   125,    -1,   125,
      18,   125,    -1,   125,    15,   125,    -1,   125,    14,   125,
      -1,   125,    -1,    83,    -1,   125,    83,   125,    -1,   125,
      83,   125,    83,   125,    -1,   126,     5,   128,    -1,    -1,
      60,    -1,    61,    -1,    62,    -1,    64,    -1,    67,    -1,
      68,    -1,    65,    -1,    66,    -1,    63,    -1,    69,    -1,
      91,     6,   124,    -1,   126,    -1,   128,     5,    60,    -1,
     128,     5,    61,    -1,   128,     5,    62,    -1,   128,     5,
      64,    -1,   128,     5,    67,    -1,   128,     5,    68,    -1,
     128,     5,    65,    -1,   128,     5,    66,    -1,   128,     5,
      63,    -1,   128,     5,    69,    -1,   128,     5,   126,    -1,
     128,     5,    91,     6,   124,    -1,   123,    -1,   129,     5,
     123,    -1,    60,    -1,    61,    -1,    62,    -1,    64,    -1,
      67,    -1,    68,    -1,    65,    -1,    66,    -1,    63,    -1,
     130,     5,    60,    -1,   130,     5,    61,    -1,   130,     5,
      62,    -1,   130,     5,    64,    -1,   130,     5,    67,    -1,
     130,     5,    68,    -1,   130,     5,    65,    -1,   130,     5,
      66,    -1,   130,     5,    63,    -1,   130,    22,    60,    -1,
     130,    22,    61,    -1,   130,    22,    62,    -1,   130,    22,
      64,    -1,   130,    22,    67,    -1,   130,    22,    65,    -1,
     130,    22,    66,    -1,   130,    22,    63,    -1,   130,    22,
      68,    -1,   132,    -1,   122,   132,    -1,   133,    -1,   133,
      31,   131,    -1,   133,    33,   131,    -1,   134,    -1,   134,
      32,    -1,    42,    -1,    39,    -1,    40,    -1,    41,    -1,
      45,    -1,   134,    34,   128,    37,    -1,   134,    35,   126,
      38,    -1,   134,    35,   126,     5,   126,    38,    -1,   134,
      35,    38,    -1,   134,    36,    91,    -1,    60,    36,    91,
      -1,    60,    34,   128,    37,    -1,    61,    36,    91,    -1,
      61,    34,   128,    37,    -1,    62,    36,    91,    -1,    62,
      34,   128,    37,    -1,    64,    36,    91,    -1,    64,    34,
     128,    37,    -1,    67,    36,    91,    -1,    67,    34,   128,
      37,    -1,    65,    36,    91,    -1,    66,    36,    91,    -1,
      65,    34,   128,    37,    -1,    66,    34,   128,    37,    -1,
      63,    36,    91,    -1,    63,    34,   128,    37,    -1,    68,
      36,    91,    -1,    68,    34,   128,    37,    -1,   134,    29,
      -1,   134,    28,    -1,    58,    34,   126,    37,    -1,    58,
      34,   127,    37,    -1,    34,   121,    37,    -1,    35,   129,
      38,    -1,    16,   130,    17,    -1,   130,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   382,   382,   486,   490,   491,   497,   498,   499,   500,
     501,   502,   503,   504,   505,   506,   507,   508,   509,   510,
     511,   512,   513,   514,   515,   516,   517,   518,   519,   520,
     521,   522,   523,   524,   525,   526,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   539,   540,   545,   545,
     545,   545,   545,   545,   545,   545,   545,   545,   548,   549,
     550,   551,   557,   558,   559,   560,   561,   562,   563,   564,
     565,   566,   567,   568,   569,   570,   571,   572,   573,   574,
     575,   576,   577,   582,   583,   584,   585,   586,   587,   588,
     589,   593,   594,   595,   596,   597,   598,   602,   603,   608,
     609,   610,   611,   612,   613,   614,   615,   616,   617,   618,
     621,   622,   627,   628,   630,   631,   633,   634,   637,   640,
     644,   645,   648,   648,   649,   650,   651,   653,   652,   669,
     668,   684,   685,   689,   691,   695,   695,   698,   700,   701,
     702,   704,   705,   706,   707,   708,   709,   711,   710,   716,
     717,   721,   722,   723,   724,   729,   731,   734,   738,   742,
     749,   752,   760,   768,   775,   776,   780,   781,   782,   783,
     784,   788,   789,   790,   791,   792,   793,   794,   795,   800,
     801,   802,   803,   807,   808,   809,   810,   811,   812,   813,
     814,   815,   816,   817,   818,   819,   820,   821,   822,   823,
     824,   825,   826,   830,   831,   832,   833,   838,   842,   843,
     844,   845,   846,   847,   848,   849,   850,   851,   852,   853,
     854,   855,   856,   857,   858,   859,   860,   861,   862,   863,
     864,   865,   868,   871,   872,   875,   876,   877,   878,   879,
     880,   881,   882,   883,   884,   885,   886,   887,   888,   889,
     890,   891,   892,   893,   894,   895,   896,   897,   898,   899,
     900,   901,   905,   906,   910,   911,   912,   916,   917,   925,
     929,   930,   931,   932,   937,   939,   940,   941,   942,   943,
     944,   945,   946,   947,   948,   949,   950,   951,   952,   953,
     954,   955,   956,   957,   958,   959,   960,   961,   962,   963,
     972,   980,   981,   982,   983
};
#endif

#if YYDEBUG || YYERROR_VERBOSE || YYTOKEN_TABLE
/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "$end", "error", "$undefined", "IF", "ELSE", "','", "'='", "SET",
  "GTGT", "LTLT", "'|'", "OR", "'&'", "AND", "NE", "EQ", "'<'", "'>'",
  "GE", "LE", "'+'", "'-'", "'*'", "'/'", "'%'", "DOTSLASH", "DOTSTAR",
  "'!'", "MOINSMOINS", "PLUSPLUS", "UNARY", "'^'", "'''", "'_'", "'('",
  "'['", "'.'", "')'", "']'", "LNUM", "DNUM", "CNUM", "ID", "FESPACEID",
  "IDPARAM", "STRING", "ENDOFFILE", "INCLUDE", "LOAD", "BIDON", "FOR",
  "WHILE", "BREAK", "CONTINUE", "RETURN", "TRY", "CATCH", "THROW", "TYPE",
  "FUNCTION", "FESPACE", "FESPACE1", "FESPACE3", "FESPACED3", "FESPACES",
  "FESPACEDS", "FESPACED2", "FESPACEL", "FESPACEDL", "VGFESPACE",
  "GFESPACE", "PLUSEQ", "MOINSEQ", "MULEQ", "DIVEQ", "DOTMULEQ",
  "DOTDIVEQ", "ARROW", "BORDER", "SOLVE", "';'", "'{'", "'}'", "':'",
  "'?'", "$accept", "start", "input", "instructions", "list_of_id_args",
  "list_of_id1", "id", "list_of_dcls", "parameters_list", "type_of_dcl",
  "ID_space", "ID_array_space", "fespace123", "fespace", "spaceIDa",
  "spaceIDb", "spaceIDs", "fespace_def", "fespace_def_list", "declaration",
  "@1", "@2", "@3", "begin", "end", "for_loop", "while_loop",
  "declaration_for", "@4", "try", "IDfor", "instruction", "@5", "catchs",
  "bornes", "border_expr", "Expr", "unop", "no_comma_expr", "no_set_expr",
  "no_ternary_expr", "sub_script_expr", "parameterstype", "parameters",
  "array", "FEarray", "unary_expr", "pow_expr", "primaryp", "primary", 0
};
#endif

# ifdef YYPRINT
/* YYTOKNUM[YYLEX-NUM] -- Internal token number corresponding to
   token YYLEX-NUM.  */
static const yytype_uint16 yytoknum[] =
{
       0,   256,   257,   258,   259,    44,    61,   260,   261,   262,
     124,   263,    38,   264,   265,   266,    60,    62,   267,   268,
      43,    45,    42,    47,    37,   269,   270,    33,   271,   272,
     273,    94,    39,    95,    40,    91,    46,    41,    93,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,   288,   289,   290,   291,   292,   293,   294,
     295,   296,   297,   298,   299,   300,   301,   302,   303,   304,
     305,   306,   307,   308,   309,   310,   311,   312,   313,   314,
      59,   123,   125,    58,    63
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    85,    86,    87,    88,    88,    89,    89,    89,    89,
      89,    89,    89,    89,    89,    89,    89,    89,    89,    89,
      89,    89,    89,    89,    89,    89,    89,    89,    89,    89,
      89,    89,    89,    89,    89,    89,    89,    89,    89,    89,
      89,    89,    89,    89,    89,    89,    90,    90,    91,    91,
      91,    91,    91,    91,    91,    91,    91,    91,    92,    92,
      92,    92,    93,    93,    93,    93,    93,    93,    93,    93,
      93,    93,    93,    93,    93,    93,    93,    93,    93,    93,
      93,    93,    93,    94,    94,    94,    94,    94,    94,    94,
      94,    95,    95,    95,    95,    95,    95,    96,    96,    97,
      97,    97,    97,    97,    97,    97,    97,    97,    97,    97,
      98,    98,    99,    99,   100,   100,   101,   101,   102,   102,
     103,   103,   105,   104,   104,   104,   104,   106,   104,   107,
     104,   108,   109,   110,   111,   113,   112,   114,   115,   115,
     115,   116,   116,   116,   116,   116,   116,   117,   116,   116,
     116,   116,   116,   116,   116,   116,   116,   116,   116,   116,
     118,   119,   119,   120,   121,   121,   122,   122,   122,   122,
     122,   123,   123,   123,   123,   123,   123,   123,   123,   124,
     124,   124,   124,   125,   125,   125,   125,   125,   125,   125,
     125,   125,   125,   125,   125,   125,   125,   125,   125,   125,
     125,   125,   125,   126,   126,   126,   126,   127,   128,   128,
     128,   128,   128,   128,   128,   128,   128,   128,   128,   128,
     128,   128,   128,   128,   128,   128,   128,   128,   128,   128,
     128,   128,   128,   129,   129,   130,   130,   130,   130,   130,
     130,   130,   130,   130,   130,   130,   130,   130,   130,   130,
     130,   130,   130,   130,   130,   130,   130,   130,   130,   130,
     130,   130,   131,   131,   132,   132,   132,   133,   133,   134,
     134,   134,   134,   134,   134,   134,   134,   134,   134,   134,
     134,   134,   134,   134,   134,   134,   134,   134,   134,   134,
     134,   134,   134,   134,   134,   134,   134,   134,   134,   134,
     134,   134,   134,   134,   134
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     0,     1,     3,     2,
       3,     2,     3,     2,     3,     2,     3,     2,     2,     3,
       3,     2,     3,     2,     3,     2,     3,     3,     5,     4,
       3,     5,     6,     7,     6,     5,     4,     5,     4,     5,
       4,     5,     4,     5,     4,     5,     1,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       4,     3,     1,     2,     2,     2,     2,     2,     1,     1,
       1,     1,     1,     2,     2,     1,     1,     2,     1,     2,
       1,     3,     3,     1,     4,     7,     6,     9,     4,     7,
       9,     1,     4,     3,     3,     6,     5,     4,     6,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     4,     1,     3,     1,     3,     2,     5,     4,     3,
       1,     3,     0,     4,     3,     2,     5,     0,    10,     0,
       9,     1,     1,     1,     1,     0,     3,     1,     1,     3,
       5,     1,     2,     2,     5,     2,     1,     0,     8,     9,
       9,     5,     5,     7,     3,     3,     6,     2,     2,     3,
       7,     7,     9,     2,     1,     3,     1,     1,     1,     1,
       1,     1,     3,     3,     3,     3,     3,     3,     3,     1,
       5,     3,     5,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     1,     1,     3,     5,     3,     0,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       1,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     5,     1,     3,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     1,     2,     1,     3,     3,     1,     2,     1,
       1,     1,     1,     1,     4,     4,     6,     3,     3,     3,
       4,     3,     4,     3,     4,     3,     4,     3,     4,     3,
       3,     4,     4,     3,     4,     3,     4,     2,     2,     4,
       4,     3,     3,     3,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,   167,   166,   168,   170,   169,     0,     0,
     270,   271,   272,   269,     0,   273,     0,     0,   133,   134,
       0,     0,     0,   137,    83,     0,   235,   236,   237,   243,
     238,   241,   242,   239,   240,   104,   105,     0,   141,   131,
       0,     0,     3,   122,   110,     0,     0,   146,     0,     0,
       0,     0,     4,     0,     0,   164,   171,   179,   304,   183,
     262,   264,   267,     0,   235,   236,   237,   243,   238,   241,
     242,   239,   240,     0,     0,   235,   236,   237,   243,   238,
     241,   242,   239,   240,     0,   233,     0,    48,    49,    53,
      50,    55,    51,    54,    57,    52,    56,     0,   120,     0,
     142,   143,   157,   158,     0,     0,     0,     0,    83,     0,
       0,   208,     0,   208,     0,   208,     0,   208,     0,   208,
       0,   208,     0,   208,     0,   208,     0,   208,     0,     0,
       1,     2,     5,     0,     0,     0,    91,   114,   116,   125,
       0,     0,     0,     0,     0,     0,   145,   263,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     298,   297,   268,   208,     0,     0,     0,   303,   301,     0,
     302,     0,     0,     0,   124,   159,     0,   204,   203,     0,
       0,     0,     0,     6,     0,   269,   235,   236,   237,   243,
     238,   241,   242,   239,   240,   218,     0,   220,     0,   279,
       0,   281,     0,   283,     0,   293,     0,   285,     0,   289,
       0,   290,     0,   287,     0,   295,     0,     0,     0,   155,
      58,     0,     0,     0,     0,    46,     0,     0,     0,   132,
     154,   135,     0,     0,   138,     0,     0,     0,   165,   172,
     173,   174,   175,   176,   177,   178,   192,   191,   195,   196,
     193,   194,   202,   201,   197,   199,   200,   198,   189,   190,
     184,   187,   188,   186,   185,   181,     0,   244,   245,   246,
     252,   247,   250,   251,   248,   249,   253,   254,   255,   260,
     256,   258,   259,   257,   261,   265,   266,     0,   277,     0,
     278,     0,   234,   235,   236,   237,   243,   238,   241,   242,
     239,   240,     0,   119,    62,     0,   121,    88,     0,   208,
     299,   300,     0,    84,     0,     0,     6,    49,    50,    55,
      51,    54,    57,    52,    56,     0,     7,     0,     6,     0,
       0,   280,   282,   284,   294,   286,   291,   292,   288,   296,
       0,     0,   163,     0,     0,     0,   123,   111,     0,     0,
      94,    93,     0,     0,   115,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   274,     0,   275,   152,    63,    64,
      65,    77,    66,    73,    74,    67,    79,     0,     0,   118,
       0,   205,   207,     0,     0,   126,     6,     0,     0,     9,
       0,    11,     0,    13,     0,    15,     0,    17,     0,    18,
       0,    21,     0,    23,     0,   129,     0,     0,    25,     0,
     219,   235,   236,   237,   243,   238,   241,   242,   239,   240,
     230,     0,   231,     0,     0,    59,     0,    61,     0,     0,
     112,   117,    47,     0,     0,    92,   136,     0,     0,   139,
       0,   151,     0,   144,   182,   180,     0,     0,    81,    82,
       0,     0,    86,     0,     0,    27,    10,    12,    14,    16,
      19,    20,    22,    24,     0,     6,    49,    50,    51,    52,
      30,     0,     0,     8,    26,   127,     0,     0,   156,    60,
       0,     0,     0,    96,     0,     0,     0,     0,   147,     0,
     276,   153,     0,    89,   206,     0,    85,    29,     6,     0,
       0,    36,     0,    38,     0,    40,     0,    42,     0,     0,
      44,     0,     0,   232,     0,     0,     0,   113,    95,     0,
       0,   140,     0,     0,     0,     0,    28,     0,    31,    37,
      39,    41,    43,    35,    45,     0,     0,   165,     0,    97,
       0,     0,   148,     0,    90,    87,    34,    32,   130,     0,
     161,     0,     0,   150,   149,     0,    33,   128,     0,    98,
       0,   162,   160
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    40,    41,    42,   345,   244,   216,   241,   323,    43,
     137,   450,    44,    45,   451,   138,    46,    98,    99,    47,
     133,   532,   492,    48,   250,    49,    50,   252,   375,    51,
     255,    52,   542,   463,   238,   239,    53,    54,    55,    56,
      57,   217,   200,   218,    86,    58,    59,    60,    61,    62
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -324
static const yytype_int16 yypact[] =
{
     841,     3,  1395,  -324,  -324,  -324,  -324,  -324,  1537,  1537,
    -324,  -324,  -324,  -324,  1979,  -324,   -24,    48,  -324,  -324,
     -10,    -1,  1537,  -324,   328,   939,  1525,  1578,  1696,  1710,
    1749,  1763,  1802,  1816,  1855,  -324,  -324,  1979,  -324,  -324,
      66,    74,   841,  -324,   147,  1202,    78,  -324,   841,   195,
     199,   100,  -324,     1,  1657,  -324,    58,    32,    64,  -324,
    -324,    40,   582,  1537,  -324,  -324,  -324,  -324,  -324,  -324,
    -324,  -324,  -324,   275,   207,    41,   255,   359,   367,   371,
     384,   388,   389,   393,    22,  -324,    24,  -324,  -324,  -324,
    -324,  -324,  -324,  -324,  -324,  -324,  -324,   131,  -324,     2,
    -324,  -324,  -324,  -324,    10,   145,  1381,   238,   172,   215,
    1979,  1214,  1979,  1214,  1979,  1214,  1979,  1214,  1979,  1214,
    1979,  1214,  1979,  1214,  1979,  1214,  1979,  1214,  1979,   248,
    -324,  -324,  -324,  1979,   274,  1962,   133,  -324,   220,  -324,
     592,  1590,  1979,  1537,   841,  1537,  -324,  -324,  1537,  1537,
    1537,  1537,  1537,  1537,  1537,  1537,  1537,  1537,  1537,  1537,
    1537,  1537,  1537,  1537,  1537,  1537,  1537,  1537,  1537,  1537,
    1537,  1537,  1537,  1537,  1537,  1537,  1934,  2052,  1537,  1537,
    -324,  -324,  -324,  1214,  1271,  1979,    60,  -324,  -324,  1537,
    -324,  1643,  1643,  1979,  -324,  -324,   273,  -324,   433,    90,
     210,    25,  1537,  1869,   301,   337,   120,   130,   146,   164,
     181,   208,   214,   304,   341,  -324,   342,  -324,   118,  -324,
     136,  -324,   148,  -324,   154,  -324,   155,  -324,   156,  -324,
     167,  -324,   169,  -324,   171,  -324,  1979,  1537,   841,  -324,
     221,    12,   332,   314,    30,  -324,  1537,  1537,  1917,  -324,
    -324,  -324,   276,    21,   348,   277,   189,   660,  -324,  -324,
    -324,  -324,  -324,  -324,  -324,  -324,  2057,  2057,  2072,  2072,
    2085,  2085,  1354,  1354,   345,   345,   345,   345,   365,   365,
    -324,  -324,  -324,  -324,  -324,   915,   934,  -324,  -324,  -324,
    -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,
    -324,  -324,  -324,  -324,  -324,  -324,  -324,   191,  -324,    34,
    -324,   841,  -324,   251,   977,   986,  1025,  1064,  1073,  1112,
    1151,  1160,   366,  -324,  -324,   206,  -324,   344,  1537,  1214,
    -324,  -324,   318,   347,    23,   362,  1869,   198,   211,   418,
     487,   499,   692,  1259,  1369,   230,   377,  1412,  1869,  1537,
    1324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,
     413,    56,  -324,  1537,  1643,  1979,  -324,  -324,  1951,  1979,
     196,  -324,   390,  1979,  -324,  1979,  1537,  1537,  1979,  1657,
     841,   376,  1537,  1537,  -324,  1381,  -324,   427,  -324,  -324,
    -324,  -324,  -324,  -324,  -324,  -324,  -324,  1537,  1643,  -324,
     379,   953,   434,   400,   403,  -324,  1869,    69,  1979,  -324,
    1979,  -324,  1979,  -324,  1979,  -324,  1979,  -324,  1979,  -324,
    1979,  -324,  1979,  -324,  1908,  -324,  1537,  1979,  -324,   231,
    -324,   375,   380,   430,   563,   727,   731,   739,   744,   822,
    -324,   456,  -324,  1537,   383,  -324,   232,  -324,  1979,   431,
    -324,   463,  -324,  1537,  1537,  -324,   464,    31,    33,   465,
     462,  -324,   442,  -324,  2040,  2040,   449,   841,  -324,  -324,
      71,  1537,   454,   457,    79,  -324,  -324,  -324,  -324,  -324,
    -324,  -324,  -324,  -324,   470,  1869,  1426,  1439,  1453,  1470,
     486,  1484,   501,  -324,  -324,  -324,  1537,   504,  -324,  -324,
      80,  1537,  1951,  -324,   475,  1537,  1537,  1979,  -324,   478,
    -324,  -324,   460,  -324,  2040,   466,  -324,   505,  1869,    84,
    1979,  -324,  1979,  -324,  1979,  -324,  1979,  -324,  1537,  1979,
    -324,  1537,   440,  -324,  1537,   503,   496,  -324,  -324,   247,
     249,  -324,   841,   507,   497,   518,  -324,    86,   528,  -324,
    -324,  -324,  -324,  -324,  -324,   490,   841,   -13,  1537,  -324,
     841,   841,  -324,   522,  -324,  -324,   554,  -324,  -324,   771,
    -324,  1979,   535,  -324,  -324,   536,  -324,  -324,   559,  -324,
     841,  -324,  -324
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -324,  -324,  -324,   -39,  -323,   150,   -14,   -67,  -189,     9,
     353,   102,  -324,  -324,  -324,  -324,  -324,   412,  -324,  -324,
    -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,  -324,
    -324,   -41,  -324,  -324,  -324,  -324,    -3,  -324,    -5,  -159,
     419,  -104,  -324,  -105,   369,   605,   142,   555,  -324,   236
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -230
static const yytype_int16 yytable[] =
{
      97,   132,   199,   325,    85,    84,   145,   193,   220,   140,
     222,   109,   224,   407,   226,   145,   228,   365,   230,   104,
     232,   100,   234,   129,   570,   429,   145,   145,   145,   189,
     332,   136,   324,   324,   110,   369,   145,    63,   145,   385,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   188,
     186,   189,   190,   333,   148,   145,   130,   571,   370,   176,
     102,   178,   386,   179,   424,   111,   512,   112,   307,   103,
     309,   146,   194,   474,   424,   369,   177,   371,   372,   424,
     195,   424,   366,   101,   444,   329,   204,   311,   219,   132,
     221,   377,   223,   405,   225,   257,   227,   475,   229,   513,
     231,   505,   233,   506,   235,   174,   175,   517,   535,   240,
     131,   245,   548,   350,   566,  -209,   -49,   330,   254,   149,
     150,   151,   152,   153,   154,  -210,   -53,   191,   253,   246,
     256,   350,   258,   259,   260,   261,   262,   263,   264,   265,
     251,  -211,   -50,   350,   111,   351,   112,  -209,   139,   350,
     350,   350,   519,   134,   113,   192,   114,  -210,   247,  -217,
     -55,   310,   350,   352,   350,   446,   350,   322,   322,    97,
     115,   144,   116,  -211,   312,   353,  -212,   -51,   105,   346,
     430,   354,   355,   356,   145,   547,   350,   362,   117,   334,
     118,  -217,   453,   196,   357,   324,   358,   107,   359,   469,
     408,   398,   347,  -215,   -54,   119,   132,   120,  -212,  -216,
     -57,   202,   360,   410,   402,   248,   380,   363,   384,   141,
     142,   454,    85,   143,   136,   424,   424,   398,   468,   324,
      87,   106,   121,   399,   122,  -215,   442,   331,   123,   203,
     124,  -216,   145,    87,   145,   364,   -68,   -49,    88,    89,
      90,    91,    92,    93,    94,    95,    96,   425,   495,   499,
     387,    88,    89,    90,    91,    92,    93,    94,    95,    96,
     176,   466,   236,   237,   560,   111,   561,   112,   -68,   113,
     327,   114,   187,    87,   503,   504,   201,   177,   447,   388,
     389,   390,   391,   392,   393,   394,   395,   396,   456,  -213,
     -52,    88,    89,    90,    91,    92,    93,    94,    95,    96,
     305,   306,   346,   409,   411,   413,   415,   417,   419,   421,
     423,   -68,   242,   428,   346,   348,   441,   533,   125,   461,
     126,  -213,   536,   -48,   105,   347,  -214,   -56,   349,   367,
     322,   240,   368,   378,   449,   452,   376,   347,   445,   245,
     379,   240,   106,   107,   459,   167,   168,   169,   170,   171,
     172,   173,   397,   457,   458,   127,   403,   128,  -214,   400,
    -221,   -49,   404,   426,   322,  -222,   -53,   169,   170,   171,
     172,   173,   346,   115,   476,   116,   477,   406,   478,   572,
     479,   117,   480,   118,   481,   119,   482,   120,   483,   111,
     490,   112,  -221,   494,   113,   347,   114,  -222,   121,   443,
     122,   493,   123,   125,   124,   126,   511,   127,   455,   128,
     412,   467,   462,   491,   245,  -223,   -50,   470,   472,   350,
     497,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
      87,   473,   496,   498,   115,   501,   116,  -223,   502,   365,
     507,   346,   521,   523,   525,   527,   509,   530,    88,    89,
      90,    91,    92,    93,    94,    95,    96,   510,   449,   515,
     180,   181,   528,   541,   347,   516,   183,   184,   185,   414,
     508,   562,   539,   540,   346,   518,   549,   531,   550,   534,
     551,   416,   552,   538,   543,   554,   328,   569,   544,   573,
     574,   556,   546,   553,   545,   198,   555,   347,   132,    87,
     198,   557,   198,   559,   198,   564,   198,   558,   198,   582,
     198,    87,   198,   563,   198,   567,   198,    88,    89,    90,
      91,    92,    93,    94,    95,    96,   565,   578,   575,    88,
      89,    90,    91,    92,    93,    94,    95,    96,  -229,   -55,
     568,   576,   579,   580,   266,   267,   268,   269,   270,   271,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     1,   581,   117,   500,   118,
    -229,   374,   198,   198,   537,   326,   361,    73,     2,   147,
     180,   181,     3,     4,   182,   460,   183,   184,   185,     5,
       6,     7,     0,     0,     0,     0,     8,     9,     0,     0,
       0,    10,    11,    12,    13,    14,     0,    15,     0,    16,
      17,     0,    18,    19,    20,    21,    22,    23,     0,     0,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,     1,     0,     0,     0,     0,     0,     0,
      37,     0,    38,    39,   249,     0,     2,     0,     0,     0,
       3,     4,     0,     0,     0,     0,     0,     5,     6,     7,
       0,     0,     0,     0,     8,     9,     0,     0,     0,    10,
      11,    12,    13,    14,   418,    15,     0,    16,    17,     0,
      18,    19,    20,    21,    22,    23,     0,     0,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,     0,  -224,   -51,    87,     0,  -227,   -54,    37,     0,
      38,    39,   381,     0,  -228,   -57,     0,   401,   198,  -225,
     -52,     0,    88,    89,    90,    91,    92,    93,    94,    95,
      96,   119,     0,   120,  -224,   121,     0,   122,  -227,   198,
       0,     0,     0,   123,     1,   124,  -228,     0,   125,     0,
     126,  -225,     0,     0,     0,     0,     0,     2,     0,     0,
       0,     3,     4,     0,     0,     0,     0,     0,     5,     6,
       7,   464,   465,     0,   198,     8,     9,     0,     0,     0,
      10,    11,    12,    13,    14,     0,    15,     0,    16,    17,
       0,    18,    19,    20,    21,    22,    23,  -226,   -56,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,     0,     0,     1,     0,     0,     0,     0,    37,
       0,    38,    39,   577,     0,     0,   127,     2,   128,  -226,
       0,     3,     4,     0,     0,     0,     0,     0,     5,     6,
       7,     0,     0,     0,     0,     8,     9,     0,     0,     0,
      10,    11,    12,    13,    14,     0,    15,     0,    16,    17,
     514,    18,    19,    20,    21,    22,    23,     0,     0,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,     0,     0,     0,     0,     0,     0,     0,    37,
       0,    38,    39,   155,   156,   157,   158,   159,   160,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   168,   169,   170,   171,   172,
     173,   155,   156,   157,   158,   159,   160,   161,   162,   163,
     164,   165,   166,   167,   168,   169,   170,   171,   172,   173,
       0,    87,   -69,   -53,     0,     0,     0,     0,     0,     0,
       0,   -70,   -50,     0,     0,     0,     0,   108,   382,    88,
      89,    90,    91,    92,    93,    94,    95,    96,     0,     0,
       0,   113,     0,   114,   -69,     0,     0,   383,     0,    87,
     115,     0,   116,   -70,     0,     0,     0,     0,    87,     0,
     -78,   -55,     0,     0,     0,     0,   471,    88,    89,    90,
      91,    92,    93,    94,    95,    96,    88,    89,    90,    91,
      92,    93,    94,    95,    96,     0,     0,   -69,     0,   117,
       0,   118,   -78,     0,     0,     0,   -70,    87,     0,   -71,
     -51,     0,     0,     0,     0,     0,     0,     0,   -75,   -54,
       0,     0,     0,     0,     0,    88,    89,    90,    91,    92,
      93,    94,    95,    96,     0,     0,     0,     0,   119,     0,
     120,   -71,     0,     0,     0,   -78,    87,   121,     0,   122,
     -75,     0,     0,     0,     0,    87,     0,   -76,   -57,     0,
       0,     0,     0,     0,    88,    89,    90,    91,    92,    93,
      94,    95,    96,    88,    89,    90,    91,    92,    93,    94,
      95,    96,     0,     0,   -71,     0,   123,     0,   124,   -76,
       0,     0,     0,   -75,    87,     0,   -72,   -52,     0,     0,
       0,     0,     0,     0,     0,   -80,   -56,     0,     0,     0,
       0,     0,    88,    89,    90,    91,    92,    93,    94,    95,
      96,     0,     0,     0,     0,   125,     0,   126,   -72,     0,
       0,     0,   -76,    87,   127,     0,   128,   -80,     0,     0,
       0,     0,    87,     0,     0,     0,     0,     0,     0,     0,
       0,    88,    89,    90,    91,    92,    93,    94,    95,    96,
      88,    89,    90,    91,    92,    93,    94,    95,    96,     0,
       2,   -72,     0,     0,     3,     4,     0,   135,     0,     0,
     -80,     5,     6,     7,    87,     0,     0,     0,     8,     9,
       0,     0,     0,    10,    11,    12,   205,     0,     0,    15,
       0,     0,    88,    89,    90,    91,    92,    93,    94,    95,
      96,   420,    74,     0,   206,   207,   208,   209,   210,   211,
     212,   213,   214,   215,     0,     0,     0,     2,     0,     0,
       0,     3,     4,     0,     0,     0,     0,   197,     5,     6,
       7,    87,     0,     0,     0,     8,     9,     0,     0,   308,
      10,    11,    12,    13,     0,     0,    15,     0,     0,    88,
      89,    90,    91,    92,    93,    94,    95,    96,     0,    74,
       0,    75,    76,    77,    78,    79,    80,    81,    82,    83,
       2,     0,     0,     0,     3,     4,     0,     0,     0,     0,
       0,     5,     6,     7,   197,     0,     0,     0,     8,     9,
       0,     0,     0,    10,    11,    12,   205,     0,     0,    15,
     163,   164,   165,   166,   167,   168,   169,   170,   171,   172,
     173,   422,    74,     0,   431,   432,   433,   434,   435,   436,
     437,   438,   439,   440,     0,     0,     0,     2,     0,     0,
       0,     3,     4,     0,     0,     0,     0,   197,     5,     6,
       7,    87,     0,     0,     0,     8,     9,     0,     0,     0,
      10,    11,    12,    13,   427,     0,    15,     0,     0,    88,
      89,    90,    91,    92,    93,    94,    95,    96,   520,    74,
       0,    75,    76,    77,    78,    79,    80,    81,    82,    83,
       0,   522,     0,     0,    87,    64,    65,    66,    67,    68,
      69,    70,    71,    72,   197,   524,     0,     0,    87,     0,
       0,     0,    88,    89,    90,    91,    92,    93,    94,    95,
      96,    87,   526,     0,     0,     0,    88,    89,    90,    91,
      92,    93,    94,    95,    96,    87,   529,     0,     0,    88,
      89,    90,    91,    92,    93,    94,    95,    96,     0,     0,
       0,     0,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,     0,     0,     0,     0,    87,     0,     0,     0,
      88,    89,    90,    91,    92,    93,    94,    95,    96,     0,
       0,   -99,     0,     0,    88,    89,    90,    91,    92,    93,
      94,    95,    96,     2,     0,     0,     0,     3,     4,   111,
     -99,   112,     0,     0,     5,     6,     7,   -99,     0,     0,
       0,     8,     9,     0,     0,     0,    10,    11,    12,    13,
       0,     0,    15,     0,     0,   -99,   -99,   -99,   -99,   -99,
     -99,   -99,   -99,   -99,  -100,    74,     0,    75,    76,    77,
      78,    79,    80,    81,    82,    83,     2,     0,     0,     0,
       3,     4,   113,  -100,   114,     0,     0,     5,     6,     7,
    -100,     0,     0,     0,     8,     9,     0,     0,     0,    10,
      11,    12,    13,     0,     0,    15,     0,     0,  -100,  -100,
    -100,  -100,  -100,  -100,  -100,  -100,  -100,     0,    24,     0,
      75,    76,    77,    78,    79,    80,    81,    82,    83,     2,
       0,     0,     0,     3,     4,     0,     0,     0,     0,     0,
       5,     6,     7,     2,     0,     0,     0,     8,     9,     0,
       0,     0,    10,    11,    12,   205,     0,     0,    15,     0,
       0,     8,     9,     0,     0,     0,    10,    11,    12,    13,
       0,    74,    15,   313,   314,   315,   316,   317,   318,   319,
     320,   321,  -101,     0,     0,    74,     0,    75,    76,    77,
      78,    79,    80,    81,    82,    83,  -108,     0,     0,     0,
     115,  -101,   116,     0,     0,     0,     0,     0,  -101,     0,
       0,     0,     0,     0,   117,  -108,   118,     0,     0,     0,
       0,     0,  -108,     0,     0,     0,  -101,  -101,  -101,  -101,
    -101,  -101,  -101,  -101,  -101,  -102,     0,     0,     0,     0,
    -108,  -108,  -108,  -108,  -108,  -108,  -108,  -108,  -108,  -106,
       0,     0,     0,   119,  -102,   120,     0,     0,     0,     0,
       0,  -102,     0,     0,     0,     0,     0,   121,  -106,   122,
       0,     0,     0,     0,     0,  -106,     0,     0,     0,  -102,
    -102,  -102,  -102,  -102,  -102,  -102,  -102,  -102,  -107,     0,
       0,     0,     0,  -106,  -106,  -106,  -106,  -106,  -106,  -106,
    -106,  -106,  -103,     0,     0,     0,   123,  -107,   124,     0,
       0,     0,     0,     0,  -107,     0,     0,     0,     0,     0,
     125,  -103,   126,     0,     0,     0,     0,     0,  -103,     0,
       0,     0,  -107,  -107,  -107,  -107,  -107,  -107,  -107,  -107,
    -107,  -109,     0,     0,     0,     0,  -103,  -103,  -103,  -103,
    -103,  -103,  -103,  -103,  -103,   335,     0,     0,     0,   127,
    -109,   128,     0,     0,     0,     0,     0,  -109,     0,     0,
       0,     0,     0,     0,   336,     0,     0,     0,     0,     0,
       0,    87,     0,     0,     0,  -109,  -109,  -109,  -109,  -109,
    -109,  -109,  -109,  -109,   484,     0,     0,   108,     0,   337,
      89,   338,   339,   340,   341,   342,   343,   344,     0,     0,
       0,     0,     0,   485,     0,     0,     0,     0,     0,     0,
      87,     0,   373,     0,     0,     0,     0,     0,     0,    87,
       0,     0,     0,     0,     0,     0,   108,     0,   486,    89,
     487,    91,   488,    93,    94,   489,    96,    88,    89,    90,
      91,    92,    93,    94,    95,    96,   448,     0,     0,     0,
       0,     0,     0,    87,   287,   288,   289,   290,   291,   292,
     293,   294,   295,     0,    87,     0,     0,     0,     0,     0,
       0,    88,    89,    90,    91,    92,    93,    94,    95,    96,
     243,    87,    88,    89,    90,    91,    92,    93,    94,    95,
      96,     0,     0,     0,     0,     0,     0,     0,     0,    88,
      89,    90,    91,    92,    93,    94,    95,    96,   155,   156,
     157,   158,   159,   160,   161,   162,   163,   164,   165,   166,
     167,   168,   169,   170,   171,   172,   173,   157,   158,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,   169,
     170,   171,   172,   173,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   168,   169,   170,   171,   172,   173,   161,
     162,   163,   164,   165,   166,   167,   168,   169,   170,   171,
     172,   173,   296,   297,   298,   299,   300,   301,   302,   303,
     304
};

static const yytype_int16 yycheck[] =
{
      14,    42,   106,   192,     9,     8,     5,     5,   113,    48,
     115,    25,   117,   336,   119,     5,   121,     5,   123,    22,
     125,    45,   127,    37,    37,   348,     5,     5,     5,     5,
       5,    45,   191,   192,    25,     5,     5,    34,     5,     5,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    37,
      63,     5,    38,    38,     6,     5,     0,    80,    38,     5,
      80,    31,    38,    33,     5,    34,     5,    36,   183,    80,
     184,    80,    80,   406,     5,     5,    22,   246,   247,     5,
      80,     5,    80,    45,    38,     5,   110,    37,   112,   140,
     114,    80,   116,    80,   118,   144,   120,    38,   122,    38,
     124,    80,   126,    80,   128,    83,    84,    38,    38,   133,
      46,   135,    38,     5,    38,     5,     6,    37,   142,    71,
      72,    73,    74,    75,    76,     5,     6,     6,   141,     6,
     143,     5,   145,   148,   149,   150,   151,   152,   153,   154,
     141,     5,     6,     5,    34,    37,    36,    37,    80,     5,
       5,     5,   485,    16,    34,    34,    36,    37,    35,     5,
       6,   185,     5,    37,     5,   364,     5,   191,   192,   193,
      34,    81,    36,    37,   189,    37,     5,     6,    16,   203,
     349,    37,    37,    37,     5,   518,     5,   238,    34,   202,
      36,    37,     6,    58,    37,   364,    37,    35,    37,   398,
      12,     5,   203,     5,     6,    34,   257,    36,    37,     5,
       6,     6,   236,    12,   329,     5,    37,     6,    37,    34,
      35,    35,   237,    34,   248,     5,     5,     5,   397,   398,
      42,    34,    34,    37,    36,    37,   350,    37,    34,    34,
      36,    37,     5,    42,     5,    34,     5,     6,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    37,    37,    37,
     311,    60,    61,    62,    63,    64,    65,    66,    67,    68,
       5,   385,    34,    35,    37,    34,    37,    36,    37,    34,
      17,    36,    17,    42,   453,   454,    58,    22,   365,   313,
     314,   315,   316,   317,   318,   319,   320,   321,   375,     5,
       6,    60,    61,    62,    63,    64,    65,    66,    67,    68,
     178,   179,   336,   337,   338,   339,   340,   341,   342,   343,
     344,    80,    58,   347,   348,    34,   350,   496,    34,   380,
      36,    37,   501,     6,    16,   336,     5,     6,     6,    17,
     364,   365,    38,     5,   368,   369,    80,   348,   363,   373,
      83,   375,    34,    35,   378,    20,    21,    22,    23,    24,
      25,    26,     6,   376,   377,    34,    58,    36,    37,    35,
       5,     6,    35,     6,   398,     5,     6,    22,    23,    24,
      25,    26,   406,    34,   408,    36,   410,    35,   412,   558,
     414,    34,   416,    36,   418,    34,   420,    36,   422,    34,
     424,    36,    37,   427,    34,   406,    36,    37,    34,     6,
      36,   426,    34,    34,    36,    36,   467,    34,    38,    36,
      12,     4,    56,   424,   448,     5,     6,    58,    38,     5,
     443,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      42,    58,     6,    80,    34,    34,    36,    37,     5,     5,
       5,   485,   486,   487,   488,   489,    34,   491,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    38,   502,    35,
      28,    29,     6,   507,   485,    38,    34,    35,    36,    12,
      38,   542,   505,   506,   518,    35,   520,     6,   522,     5,
     524,    12,   526,    38,    36,   529,    83,   556,    58,   560,
     561,    81,    17,   528,    58,   106,   531,   518,   569,    42,
     111,   534,   113,    37,   115,    38,   117,    34,   119,   580,
     121,    42,   123,    36,   125,    17,   127,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    38,   571,    36,    60,
      61,    62,    63,    64,    65,    66,    67,    68,     5,     6,
      80,    17,    37,    37,   155,   156,   157,   158,   159,   160,
     161,   162,   163,   164,   165,   166,   167,   168,   169,   170,
     171,   172,   173,   174,   175,     3,    37,    34,   448,    36,
      37,   248,   183,   184,   502,   193,   237,     2,    16,    54,
      28,    29,    20,    21,    32,   379,    34,    35,    36,    27,
      28,    29,    -1,    -1,    -1,    -1,    34,    35,    -1,    -1,
      -1,    39,    40,    41,    42,    43,    -1,    45,    -1,    47,
      48,    -1,    50,    51,    52,    53,    54,    55,    -1,    -1,
      58,    59,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    69,    70,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      78,    -1,    80,    81,    82,    -1,    16,    -1,    -1,    -1,
      20,    21,    -1,    -1,    -1,    -1,    -1,    27,    28,    29,
      -1,    -1,    -1,    -1,    34,    35,    -1,    -1,    -1,    39,
      40,    41,    42,    43,    12,    45,    -1,    47,    48,    -1,
      50,    51,    52,    53,    54,    55,    -1,    -1,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    -1,     5,     6,    42,    -1,     5,     6,    78,    -1,
      80,    81,    82,    -1,     5,     6,    -1,   328,   329,     5,
       6,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    34,    -1,    36,    37,    34,    -1,    36,    37,   350,
      -1,    -1,    -1,    34,     3,    36,    37,    -1,    34,    -1,
      36,    37,    -1,    -1,    -1,    -1,    -1,    16,    -1,    -1,
      -1,    20,    21,    -1,    -1,    -1,    -1,    -1,    27,    28,
      29,   382,   383,    -1,   385,    34,    35,    -1,    -1,    -1,
      39,    40,    41,    42,    43,    -1,    45,    -1,    47,    48,
      -1,    50,    51,    52,    53,    54,    55,     5,     6,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    -1,    -1,     3,    -1,    -1,    -1,    -1,    78,
      -1,    80,    81,    82,    -1,    -1,    34,    16,    36,    37,
      -1,    20,    21,    -1,    -1,    -1,    -1,    -1,    27,    28,
      29,    -1,    -1,    -1,    -1,    34,    35,    -1,    -1,    -1,
      39,    40,    41,    42,    43,    -1,    45,    -1,    47,    48,
     471,    50,    51,    52,    53,    54,    55,    -1,    -1,    58,
      59,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    78,
      -1,    80,    81,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      -1,    42,     5,     6,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     5,     6,    -1,    -1,    -1,    -1,    58,    83,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    -1,
      -1,    34,    -1,    36,    37,    -1,    -1,    83,    -1,    42,
      34,    -1,    36,    37,    -1,    -1,    -1,    -1,    42,    -1,
       5,     6,    -1,    -1,    -1,    -1,    83,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    -1,    -1,    80,    -1,    34,
      -1,    36,    37,    -1,    -1,    -1,    80,    42,    -1,     5,
       6,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     5,     6,
      -1,    -1,    -1,    -1,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    -1,    -1,    -1,    -1,    34,    -1,
      36,    37,    -1,    -1,    -1,    80,    42,    34,    -1,    36,
      37,    -1,    -1,    -1,    -1,    42,    -1,     5,     6,    -1,
      -1,    -1,    -1,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    -1,    -1,    80,    -1,    34,    -1,    36,    37,
      -1,    -1,    -1,    80,    42,    -1,     5,     6,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     5,     6,    -1,    -1,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    -1,    -1,    -1,    -1,    34,    -1,    36,    37,    -1,
      -1,    -1,    80,    42,    34,    -1,    36,    37,    -1,    -1,
      -1,    -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    -1,
      16,    80,    -1,    -1,    20,    21,    -1,    35,    -1,    -1,
      80,    27,    28,    29,    42,    -1,    -1,    -1,    34,    35,
      -1,    -1,    -1,    39,    40,    41,    42,    -1,    -1,    45,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    12,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    -1,    -1,    -1,    16,    -1,    -1,
      -1,    20,    21,    -1,    -1,    -1,    -1,    83,    27,    28,
      29,    42,    -1,    -1,    -1,    34,    35,    -1,    -1,    38,
      39,    40,    41,    42,    -1,    -1,    45,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    58,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      16,    -1,    -1,    -1,    20,    21,    -1,    -1,    -1,    -1,
      -1,    27,    28,    29,    83,    -1,    -1,    -1,    34,    35,
      -1,    -1,    -1,    39,    40,    41,    42,    -1,    -1,    45,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    12,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    69,    -1,    -1,    -1,    16,    -1,    -1,
      -1,    20,    21,    -1,    -1,    -1,    -1,    83,    27,    28,
      29,    42,    -1,    -1,    -1,    34,    35,    -1,    -1,    -1,
      39,    40,    41,    42,    12,    -1,    45,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    12,    58,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      -1,    12,    -1,    -1,    42,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    83,    12,    -1,    -1,    42,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    42,    12,    -1,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    42,    12,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    -1,
      -1,    -1,    42,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    -1,
      -1,    16,    -1,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    16,    -1,    -1,    -1,    20,    21,    34,
      35,    36,    -1,    -1,    27,    28,    29,    42,    -1,    -1,
      -1,    34,    35,    -1,    -1,    -1,    39,    40,    41,    42,
      -1,    -1,    45,    -1,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    16,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    16,    -1,    -1,    -1,
      20,    21,    34,    35,    36,    -1,    -1,    27,    28,    29,
      42,    -1,    -1,    -1,    34,    35,    -1,    -1,    -1,    39,
      40,    41,    42,    -1,    -1,    45,    -1,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    -1,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    16,
      -1,    -1,    -1,    20,    21,    -1,    -1,    -1,    -1,    -1,
      27,    28,    29,    16,    -1,    -1,    -1,    34,    35,    -1,
      -1,    -1,    39,    40,    41,    42,    -1,    -1,    45,    -1,
      -1,    34,    35,    -1,    -1,    -1,    39,    40,    41,    42,
      -1,    58,    45,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    16,    -1,    -1,    58,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    16,    -1,    -1,    -1,
      34,    35,    36,    -1,    -1,    -1,    -1,    -1,    42,    -1,
      -1,    -1,    -1,    -1,    34,    35,    36,    -1,    -1,    -1,
      -1,    -1,    42,    -1,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    16,    -1,    -1,    -1,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    16,
      -1,    -1,    -1,    34,    35,    36,    -1,    -1,    -1,    -1,
      -1,    42,    -1,    -1,    -1,    -1,    -1,    34,    35,    36,
      -1,    -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    16,    -1,
      -1,    -1,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    16,    -1,    -1,    -1,    34,    35,    36,    -1,
      -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,    -1,    -1,
      34,    35,    36,    -1,    -1,    -1,    -1,    -1,    42,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    16,    -1,    -1,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    16,    -1,    -1,    -1,    34,
      35,    36,    -1,    -1,    -1,    -1,    -1,    42,    -1,    -1,
      -1,    -1,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,
      -1,    42,    -1,    -1,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    68,    16,    -1,    -1,    58,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    -1,    -1,
      -1,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,    -1,
      42,    -1,    35,    -1,    -1,    -1,    -1,    -1,    -1,    42,
      -1,    -1,    -1,    -1,    -1,    -1,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    35,    -1,    -1,    -1,
      -1,    -1,    -1,    42,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    -1,    42,    -1,    -1,    -1,    -1,    -1,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      58,    42,    60,    61,    62,    63,    64,    65,    66,    67,
      68,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    68,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    60,    61,    62,    63,    64,    65,    66,    67,
      68
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,    16,    20,    21,    27,    28,    29,    34,    35,
      39,    40,    41,    42,    43,    45,    47,    48,    50,    51,
      52,    53,    54,    55,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    78,    80,    81,
      86,    87,    88,    94,    97,    98,   101,   104,   108,   110,
     111,   114,   116,   121,   122,   123,   124,   125,   130,   131,
     132,   133,   134,    34,    60,    61,    62,    63,    64,    65,
      66,    67,    68,   130,    58,    60,    61,    62,    63,    64,
      65,    66,    67,    68,   121,   123,   129,    42,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    91,   102,   103,
      45,    45,    80,    80,   121,    16,    34,    35,    58,    91,
      94,    34,    36,    34,    36,    34,    36,    34,    36,    34,
      36,    34,    36,    34,    36,    34,    36,    34,    36,    91,
       0,    46,   116,   105,    16,    35,    91,    95,   100,    80,
      88,    34,    35,    34,    81,     5,    80,   132,     6,    71,
      72,    73,    74,    75,    76,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    83,    84,     5,    22,    31,    33,
      28,    29,    32,    34,    35,    36,   121,    17,    37,     5,
      38,     6,    34,     5,    80,    80,    58,    83,   125,   126,
     127,    58,     6,    34,    91,    42,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    91,   126,   128,    91,
     128,    91,   128,    91,   128,    91,   128,    91,   128,    91,
     128,    91,   128,    91,   128,    91,    34,    35,   119,   120,
      91,    92,    58,    58,    90,    91,     6,    35,     5,    82,
     109,    94,   112,   121,    91,   115,   121,    88,   121,   123,
     123,   123,   123,   123,   123,   123,   125,   125,   125,   125,
     125,   125,   125,   125,   125,   125,   125,   125,   125,   125,
     125,   125,   125,   125,   125,   125,   125,    60,    61,    62,
      63,    64,    65,    66,    67,    68,    60,    61,    62,    63,
      64,    65,    66,    67,    68,   131,   131,   128,    38,   126,
      91,    37,   123,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    91,    93,   124,    93,   102,    17,    83,     5,
      37,    37,     5,    38,   121,    16,    35,    60,    62,    63,
      64,    65,    66,    67,    68,    89,    91,    94,    34,     6,
       5,    37,    37,    37,    37,    37,    37,    37,    37,    37,
      91,   129,   116,     6,    34,     5,    80,    17,    38,     5,
      38,   124,   124,    35,    95,   113,    80,    80,     5,    83,
      37,    82,    83,    83,    37,     5,    38,   116,    91,    91,
      91,    91,    91,    91,    91,    91,    91,     6,     5,    37,
      35,   125,   128,    58,    35,    80,    35,    89,    12,    91,
      12,    91,    12,    91,    12,    91,    12,    91,    12,    91,
      12,    91,    12,    91,     5,    37,     6,    12,    91,    89,
     124,    60,    61,    62,    63,    64,    65,    66,    67,    68,
      69,    91,   126,     6,    38,   123,    93,    92,    35,    91,
      96,    99,    91,     6,    35,    38,    92,   121,   121,    91,
     134,   116,    56,   118,   125,   125,   126,     4,   124,    93,
      58,    83,    38,    58,    89,    38,    91,    91,    91,    91,
      91,    91,    91,    91,    16,    35,    60,    62,    64,    67,
      91,    94,   107,   123,    91,    37,     6,   121,    80,    37,
      90,    34,     5,   124,   124,    80,    80,     5,    38,    34,
      38,   116,     5,    38,   125,    35,    38,    38,    35,    89,
      12,    91,    12,    91,    12,    91,    12,    91,     6,    12,
      91,     6,   106,   124,     5,    38,   124,    96,    38,   121,
     121,    91,   117,    36,    58,    58,    17,    89,    38,    91,
      91,    91,    91,   123,    91,   123,    81,   121,    34,    37,
      37,    37,   116,    36,    38,    38,    38,    17,    80,    88,
      37,    80,   124,   116,   116,    36,    17,    82,    91,    37,
      37,    37,   116
};

#define yyerrok		(yyerrstatus = 0)
#define yyclearin	(yychar = YYEMPTY)
#define YYEMPTY		(-2)
#define YYEOF		0

#define YYACCEPT	goto yyacceptlab
#define YYABORT		goto yyabortlab
#define YYERROR		goto yyerrorlab


/* Like YYERROR except do call yyerror.  This remains here temporarily
   to ease the transition to the new meaning of YYERROR, for GCC.
   Once GCC version 2 has supplanted version 1, this can go.  */

#define YYFAIL		goto yyerrlab

#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)					\
do								\
  if (yychar == YYEMPTY && yylen == 1)				\
    {								\
      yychar = (Token);						\
      yylval = (Value);						\
      yytoken = YYTRANSLATE (yychar);				\
      YYPOPSTACK (1);						\
      goto yybackup;						\
    }								\
  else								\
    {								\
      yyerror (YY_("syntax error: cannot back up")); \
      YYERROR;							\
    }								\
while (YYID (0))


#define YYTERROR	1
#define YYERRCODE	256


/* YYLLOC_DEFAULT -- Set CURRENT to span from RHS[1] to RHS[N].
   If N is 0, then set CURRENT to the empty location which ends
   the previous symbol: RHS[0] (always defined).  */

#define YYRHSLOC(Rhs, K) ((Rhs)[K])
#ifndef YYLLOC_DEFAULT
# define YYLLOC_DEFAULT(Current, Rhs, N)				\
    do									\
      if (YYID (N))                                                    \
	{								\
	  (Current).first_line   = YYRHSLOC (Rhs, 1).first_line;	\
	  (Current).first_column = YYRHSLOC (Rhs, 1).first_column;	\
	  (Current).last_line    = YYRHSLOC (Rhs, N).last_line;		\
	  (Current).last_column  = YYRHSLOC (Rhs, N).last_column;	\
	}								\
      else								\
	{								\
	  (Current).first_line   = (Current).last_line   =		\
	    YYRHSLOC (Rhs, 0).last_line;				\
	  (Current).first_column = (Current).last_column =		\
	    YYRHSLOC (Rhs, 0).last_column;				\
	}								\
    while (YYID (0))
#endif


/* YY_LOCATION_PRINT -- Print the location on the stream.
   This macro was not mandated originally: define only if we know
   we won't break user code: when these are the locations we know.  */

#ifndef YY_LOCATION_PRINT
# if defined YYLTYPE_IS_TRIVIAL && YYLTYPE_IS_TRIVIAL
#  define YY_LOCATION_PRINT(File, Loc)			\
     fprintf (File, "%d.%d-%d.%d",			\
	      (Loc).first_line, (Loc).first_column,	\
	      (Loc).last_line,  (Loc).last_column)
# else
#  define YY_LOCATION_PRINT(File, Loc) ((void) 0)
# endif
#endif


/* YYLEX -- calling `yylex' with the right arguments.  */

#ifdef YYLEX_PARAM
# define YYLEX yylex (YYLEX_PARAM)
#else
# define YYLEX yylex ()
#endif

/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)			\
do {						\
  if (yydebug)					\
    YYFPRINTF Args;				\
} while (YYID (0))

# define YY_SYMBOL_PRINT(Title, Type, Value, Location)			  \
do {									  \
  if (yydebug)								  \
    {									  \
      YYFPRINTF (stderr, "%s ", Title);					  \
      yy_symbol_print (stderr,						  \
		  Type, Value); \
      YYFPRINTF (stderr, "\n");						  \
    }									  \
} while (YYID (0))


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_value_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_value_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (!yyvaluep)
    return;
# ifdef YYPRINT
  if (yytype < YYNTOKENS)
    YYPRINT (yyoutput, yytoknum[yytype], *yyvaluep);
# else
  YYUSE (yyoutput);
# endif
  switch (yytype)
    {
      default:
	break;
    }
}


/*--------------------------------.
| Print this symbol on YYOUTPUT.  |
`--------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_symbol_print (FILE *yyoutput, int yytype, YYSTYPE const * const yyvaluep)
#else
static void
yy_symbol_print (yyoutput, yytype, yyvaluep)
    FILE *yyoutput;
    int yytype;
    YYSTYPE const * const yyvaluep;
#endif
{
  if (yytype < YYNTOKENS)
    YYFPRINTF (yyoutput, "token %s (", yytname[yytype]);
  else
    YYFPRINTF (yyoutput, "nterm %s (", yytname[yytype]);

  yy_symbol_value_print (yyoutput, yytype, yyvaluep);
  YYFPRINTF (yyoutput, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_stack_print (yytype_int16 *bottom, yytype_int16 *top)
#else
static void
yy_stack_print (bottom, top)
    yytype_int16 *bottom;
    yytype_int16 *top;
#endif
{
  YYFPRINTF (stderr, "Stack now");
  for (; bottom <= top; ++bottom)
    YYFPRINTF (stderr, " %d", *bottom);
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)				\
do {								\
  if (yydebug)							\
    yy_stack_print ((Bottom), (Top));				\
} while (YYID (0))


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yy_reduce_print (YYSTYPE *yyvsp, int yyrule)
#else
static void
yy_reduce_print (yyvsp, yyrule)
    YYSTYPE *yyvsp;
    int yyrule;
#endif
{
  int yynrhs = yyr2[yyrule];
  int yyi;
  unsigned long int yylno = yyrline[yyrule];
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %lu):\n",
	     yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      fprintf (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr, yyrhs[yyprhs[yyrule] + yyi],
		       &(yyvsp[(yyi + 1) - (yynrhs)])
		       		       );
      fprintf (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)		\
do {					\
  if (yydebug)				\
    yy_reduce_print (yyvsp, Rule); \
} while (YYID (0))

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args)
# define YY_SYMBOL_PRINT(Title, Type, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef	YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif



#if YYERROR_VERBOSE

# ifndef yystrlen
#  if defined __GLIBC__ && defined _STRING_H
#   define yystrlen strlen
#  else
/* Return the length of YYSTR.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static YYSIZE_T
yystrlen (const char *yystr)
#else
static YYSIZE_T
yystrlen (yystr)
    const char *yystr;
#endif
{
  YYSIZE_T yylen;
  for (yylen = 0; yystr[yylen]; yylen++)
    continue;
  return yylen;
}
#  endif
# endif

# ifndef yystpcpy
#  if defined __GLIBC__ && defined _STRING_H && defined _GNU_SOURCE
#   define yystpcpy stpcpy
#  else
/* Copy YYSRC to YYDEST, returning the address of the terminating '\0' in
   YYDEST.  */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static char *
yystpcpy (char *yydest, const char *yysrc)
#else
static char *
yystpcpy (yydest, yysrc)
    char *yydest;
    const char *yysrc;
#endif
{
  char *yyd = yydest;
  const char *yys = yysrc;

  while ((*yyd++ = *yys++) != '\0')
    continue;

  return yyd - 1;
}
#  endif
# endif

# ifndef yytnamerr
/* Copy to YYRES the contents of YYSTR after stripping away unnecessary
   quotes and backslashes, so that it's suitable for yyerror.  The
   heuristic is that double-quoting is unnecessary unless the string
   contains an apostrophe, a comma, or backslash (other than
   backslash-backslash).  YYSTR is taken from yytname.  If YYRES is
   null, do not copy; instead, return the length of what the result
   would have been.  */
static YYSIZE_T
yytnamerr (char *yyres, const char *yystr)
{
  if (*yystr == '"')
    {
      YYSIZE_T yyn = 0;
      char const *yyp = yystr;

      for (;;)
	switch (*++yyp)
	  {
	  case '\'':
	  case ',':
	    goto do_not_strip_quotes;

	  case '\\':
	    if (*++yyp != '\\')
	      goto do_not_strip_quotes;
	    /* Fall through.  */
	  default:
	    if (yyres)
	      yyres[yyn] = *yyp;
	    yyn++;
	    break;

	  case '"':
	    if (yyres)
	      yyres[yyn] = '\0';
	    return yyn;
	  }
    do_not_strip_quotes: ;
    }

  if (! yyres)
    return yystrlen (yystr);

  return yystpcpy (yyres, yystr) - yyres;
}
# endif

/* Copy into YYRESULT an error message about the unexpected token
   YYCHAR while in state YYSTATE.  Return the number of bytes copied,
   including the terminating null byte.  If YYRESULT is null, do not
   copy anything; just return the number of bytes that would be
   copied.  As a special case, return 0 if an ordinary "syntax error"
   message will do.  Return YYSIZE_MAXIMUM if overflow occurs during
   size calculation.  */
static YYSIZE_T
yysyntax_error (char *yyresult, int yystate, int yychar)
{
  int yyn = yypact[yystate];

  if (! (YYPACT_NINF < yyn && yyn <= YYLAST))
    return 0;
  else
    {
      int yytype = YYTRANSLATE (yychar);
      YYSIZE_T yysize0 = yytnamerr (0, yytname[yytype]);
      YYSIZE_T yysize = yysize0;
      YYSIZE_T yysize1;
      int yysize_overflow = 0;
      enum { YYERROR_VERBOSE_ARGS_MAXIMUM = 5 };
      char const *yyarg[YYERROR_VERBOSE_ARGS_MAXIMUM];
      int yyx;

# if 0
      /* This is so xgettext sees the translatable formats that are
	 constructed on the fly.  */
      YY_("syntax error, unexpected %s");
      YY_("syntax error, unexpected %s, expecting %s");
      YY_("syntax error, unexpected %s, expecting %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s");
      YY_("syntax error, unexpected %s, expecting %s or %s or %s or %s");
# endif
      char *yyfmt;
      char const *yyf;
      static char const yyunexpected[] = "syntax error, unexpected %s";
      static char const yyexpecting[] = ", expecting %s";
      static char const yyor[] = " or %s";
      char yyformat[sizeof yyunexpected
		    + sizeof yyexpecting - 1
		    + ((YYERROR_VERBOSE_ARGS_MAXIMUM - 2)
		       * (sizeof yyor - 1))];
      char const *yyprefix = yyexpecting;

      /* Start YYX at -YYN if negative to avoid negative indexes in
	 YYCHECK.  */
      int yyxbegin = yyn < 0 ? -yyn : 0;

      /* Stay within bounds of both yycheck and yytname.  */
      int yychecklim = YYLAST - yyn + 1;
      int yyxend = yychecklim < YYNTOKENS ? yychecklim : YYNTOKENS;
      int yycount = 1;

      yyarg[0] = yytname[yytype];
      yyfmt = yystpcpy (yyformat, yyunexpected);

      for (yyx = yyxbegin; yyx < yyxend; ++yyx)
	if (yycheck[yyx + yyn] == yyx && yyx != YYTERROR)
	  {
	    if (yycount == YYERROR_VERBOSE_ARGS_MAXIMUM)
	      {
		yycount = 1;
		yysize = yysize0;
		yyformat[sizeof yyunexpected - 1] = '\0';
		break;
	      }
	    yyarg[yycount++] = yytname[yyx];
	    yysize1 = yysize + yytnamerr (0, yytname[yyx]);
	    yysize_overflow |= (yysize1 < yysize);
	    yysize = yysize1;
	    yyfmt = yystpcpy (yyfmt, yyprefix);
	    yyprefix = yyor;
	  }

      yyf = YY_(yyformat);
      yysize1 = yysize + yystrlen (yyf);
      yysize_overflow |= (yysize1 < yysize);
      yysize = yysize1;

      if (yysize_overflow)
	return YYSIZE_MAXIMUM;

      if (yyresult)
	{
	  /* Avoid sprintf, as that infringes on the user's name space.
	     Don't have undefined behavior even if the translation
	     produced a string with the wrong number of "%s"s.  */
	  char *yyp = yyresult;
	  int yyi = 0;
	  while ((*yyp = *yyf) != '\0')
	    {
	      if (*yyp == '%' && yyf[1] == 's' && yyi < yycount)
		{
		  yyp += yytnamerr (yyp, yyarg[yyi++]);
		  yyf += 2;
		}
	      else
		{
		  yyp++;
		  yyf++;
		}
	    }
	}
      return yysize;
    }
}
#endif /* YYERROR_VERBOSE */


/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

/*ARGSUSED*/
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
static void
yydestruct (const char *yymsg, int yytype, YYSTYPE *yyvaluep)
#else
static void
yydestruct (yymsg, yytype, yyvaluep)
    const char *yymsg;
    int yytype;
    YYSTYPE *yyvaluep;
#endif
{
  YYUSE (yyvaluep);

  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yytype, yyvaluep, yylocationp);

  switch (yytype)
    {

      default:
	break;
    }
}


/* Prevent warnings from -Wmissing-prototypes.  */

#ifdef YYPARSE_PARAM
#if defined __STDC__ || defined __cplusplus
int yyparse (void *YYPARSE_PARAM);
#else
int yyparse ();
#endif
#else /* ! YYPARSE_PARAM */
#if defined __STDC__ || defined __cplusplus
int yyparse (void);
#else
int yyparse ();
#endif
#endif /* ! YYPARSE_PARAM */



/* The look-ahead symbol.  */
int yychar;

/* The semantic value of the look-ahead symbol.  */
YYSTYPE yylval;

/* Number of syntax errors so far.  */
int yynerrs;



/*----------.
| yyparse.  |
`----------*/

#ifdef YYPARSE_PARAM
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void *YYPARSE_PARAM)
#else
int
yyparse (YYPARSE_PARAM)
    void *YYPARSE_PARAM;
#endif
#else /* ! YYPARSE_PARAM */
#if (defined __STDC__ || defined __C99__FUNC__ \
     || defined __cplusplus || defined _MSC_VER)
int
yyparse (void)
#else
int
yyparse ()

#endif
#endif
{
  
  int yystate;
  int yyn;
  int yyresult;
  /* Number of tokens to shift before error messages enabled.  */
  int yyerrstatus;
  /* Look-ahead token as an internal (translated) token number.  */
  int yytoken = 0;
#if YYERROR_VERBOSE
  /* Buffer for error messages, and its allocated size.  */
  char yymsgbuf[128];
  char *yymsg = yymsgbuf;
  YYSIZE_T yymsg_alloc = sizeof yymsgbuf;
#endif

  /* Three stacks and their tools:
     `yyss': related to states,
     `yyvs': related to semantic values,
     `yyls': related to locations.

     Refer to the stacks thru separate pointers, to allow yyoverflow
     to reallocate them elsewhere.  */

  /* The state stack.  */
  yytype_int16 yyssa[YYINITDEPTH];
  yytype_int16 *yyss = yyssa;
  yytype_int16 *yyssp;

  /* The semantic value stack.  */
  YYSTYPE yyvsa[YYINITDEPTH];
  YYSTYPE *yyvs = yyvsa;
  YYSTYPE *yyvsp;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  YYSIZE_T yystacksize = YYINITDEPTH;

  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;


  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yystate = 0;
  yyerrstatus = 0;
  yynerrs = 0;
  yychar = YYEMPTY;		/* Cause a token to be read.  */

  /* Initialize stack pointers.
     Waste one element of value and location stack
     so that they stay on the same level as the state stack.
     The wasted elements are never initialized.  */

  yyssp = yyss;
  yyvsp = yyvs;

  goto yysetstate;

/*------------------------------------------------------------.
| yynewstate -- Push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
 yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;

 yysetstate:
  *yyssp = yystate;

  if (yyss + yystacksize - 1 <= yyssp)
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYSIZE_T yysize = yyssp - yyss + 1;

#ifdef yyoverflow
      {
	/* Give user a chance to reallocate the stack.  Use copies of
	   these so that the &'s don't force the real ones into
	   memory.  */
	YYSTYPE *yyvs1 = yyvs;
	yytype_int16 *yyss1 = yyss;


	/* Each stack pointer address is followed by the size of the
	   data in use in that stack, in bytes.  This used to be a
	   conditional around just the two extra args, but that might
	   be undefined if yyoverflow is a macro.  */
	yyoverflow (YY_("memory exhausted"),
		    &yyss1, yysize * sizeof (*yyssp),
		    &yyvs1, yysize * sizeof (*yyvsp),

		    &yystacksize);

	yyss = yyss1;
	yyvs = yyvs1;
      }
#else /* no yyoverflow */
# ifndef YYSTACK_RELOCATE
      goto yyexhaustedlab;
# else
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
	goto yyexhaustedlab;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
	yystacksize = YYMAXDEPTH;

      {
	yytype_int16 *yyss1 = yyss;
	union yyalloc *yyptr =
	  (union yyalloc *) YYSTACK_ALLOC (YYSTACK_BYTES (yystacksize));
	if (! yyptr)
	  goto yyexhaustedlab;
	YYSTACK_RELOCATE (yyss);
	YYSTACK_RELOCATE (yyvs);

#  undef YYSTACK_RELOCATE
	if (yyss1 != yyssa)
	  YYSTACK_FREE (yyss1);
      }
# endif
#endif /* no yyoverflow */

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;


      YYDPRINTF ((stderr, "Stack size increased to %lu\n",
		  (unsigned long int) yystacksize));

      if (yyss + yystacksize - 1 <= yyssp)
	YYABORT;
    }

  YYDPRINTF ((stderr, "Entering state %d\n", yystate));

  goto yybackup;

/*-----------.
| yybackup.  |
`-----------*/
yybackup:

  /* Do appropriate processing given the current state.  Read a
     look-ahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to look-ahead token.  */
  yyn = yypact[yystate];
  if (yyn == YYPACT_NINF)
    goto yydefault;

  /* Not known => get a look-ahead token if don't already have one.  */

  /* YYCHAR is either YYEMPTY or YYEOF or a valid look-ahead symbol.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token: "));
      yychar = YYLEX;
    }

  if (yychar <= YYEOF)
    {
      yychar = yytoken = YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yyn == 0 || yyn == YYTABLE_NINF)
	goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the look-ahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);

  /* Discard the shifted token unless it is eof.  */
  if (yychar != YYEOF)
    yychar = YYEMPTY;

  yystate = yyn;
  *++yyvsp = yylval;

  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- Do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     `$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
        case 2:
#line 382 "lg.ypp"
    {
                        // pause()/debug console lean path (see AFunction.cpp
                        // OneOperatorPause / E_pause, and Compile() above):
                        // when this parse was triggered recursively from
                        // inside a running pause() breakpoint,
                        // ff_pauseNestedStack is the ALREADY-LIVE Stack of
                        // the outer, still-executing script. Eval directly
                        // against it and skip everything below -- the
                        // one-shot, whole-program bookkeeping
                        // (fingraphique/ThePlotStream teardown, ShowAlloc,
                        // a brand new newStack()) is neither needed nor
                        // safe to run again mid-program.
                        extern Stack ff_pauseNestedStack;
                        if (ff_pauseNestedStack) {
                          (yyvsp[(1) - (2)].cinst).setclose(Block::snewclose(currentblock));
                          try {
                            (yyvsp[(1) - (2)].cinst).eval(ff_pauseNestedStack);
                          }
                          catch ( E_exception & e)  {
                            cerr << e.what() << " ,  mpirank " << mpirank << endl;
                            return 1; }
                          catch( Error & err) {
                            cerr << err.what() << endl;
                            cerr << " err code " << err.errcode() << " ,  mpirank " << mpirank << endl;
                            return err.errcode();
                          }
                          catch( ...) { cerr << "Strange catch exception ???\n";
                            cerr << " at exec line  " << TheCurrentLine << " ,  mpirank " << mpirank << endl;
                            return 1;
                          }
                          return 0;
                        }
                        if(  ffapi::ff_justcompile) exit(0);
    // clean FH  mach 2014
		        const char *  magicffglut="#!ffglutdata4.1\n";// for complex and vector 3d plot
			//FFCS: divert stream to FFCS
                        if(ThePlotStream) ffapi::fwriteinit(magicffglut,strlen(magicffglut),1,ThePlotStream);

                        // <<sizestack_set>>
                        size_t sizestack = currentblock->size()+1024 ; //  before close

                        // <<close_final_block>>
                       // $1+=currentblock->close(currentblock);
                       (yyvsp[(1) - (2)].cinst).setclose(Block::snewclose(currentblock));// Sep 2016 FH
                        if(verbosity>2 || ( (mpirank==0) && verbosity)) cout << " sizestack + 1024 =" << sizestack << "  ( " << sizestack-1024 <<" )\n" ;
                        size_t lg0,lg1;
                        ffapi::ifchtmpdir(); // change  to tmp after compile FH sep 2015 ...
                        int NbPtr = ShowAlloc("init execution ",lg0); // number of un delele ptr
                        debugstack= new vector<pair<const E_Routine*,int> >;
                        size_t stu0=storageused(); // get Storage usage
			UnShowAlloc =0;// add FH for parallee
                        if(verbosity>2  || ( (mpirank==0) && verbosity) ) cout << endl;
                        {

                            // <<create_global_FF_stack>> calls [[file:../fflib/ffstack.hpp::newStack]]

                            Stack stack = newStack(sizestack);

                        double CPUcompile= CPUtime();
                        try {

                          // <<evaluate_parsed_FF_script>> calls [[file:../fflib/AFunction.hpp::CListOfInst::eval]]
                          (yyvsp[(1) - (2)].cinst).eval(stack);
                        }
                        catch ( E_exception & e)  {
                          cerr << e.what() << " ,  mpirank " << mpirank << endl;
                          ffCtrlCAfterError();
                          return 1; }
                        catch( Error & err) {
                          cerr << err.what() << endl;
			  cerr << " err code " << err.errcode() << " ,  mpirank " << mpirank << endl;
                          ffCtrlCAfterError();
                          return err.errcode();
                        }
                         catch( ...) { cerr << "Strange catch exception ???\n";
                          cerr << " at exec line  " << TheCurrentLine << " ,  mpirank " << mpirank << endl;
                          ffCtrlCAfterError();
                          return 1;
                         }

                        if(verbosity)  cout << "times: compile "<< CPUcompile-CPUcompileInit <<"s, execution "
			    <<  CPUtime()-CPUcompile  <<"s,  mpirank:" << mpirank << endl;


                        // <<delete_global_FF_stack>>

                        deleteStack(stack);

                        //debugstack.clear()
                        }
                        fingraphique();
			//FFCS: divert stream to FFCS
			if(ThePlotStream) {ffapi::ff_pclose(ThePlotStream); ThePlotStream=0;}
			UnShowAlloc =1;
                        if(debugstack) delete debugstack;
                        NbPtr = ShowAlloc("end execution -- ",lg1) - NbPtr;
                        long stu1 =storageused()-stu0    ;


			    if (verbosity && (NbPtr || (stu1>100000) )) { cout << " ######## unfreed pointers   " << NbPtr
			                      << " Nb pointer,   " <<  lg1-lg0 << "Bytes " << " ,  mpirank " << mpirank << ", memory leak ="<< stu1 <<  endl;}
  return 0;;}
    break;

  case 4:
#line 490 "lg.ypp"
    {ff_dbg_lookahead=(yychar!=YYEMPTY);(yyval.cinst) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 5:
#line 491 "lg.ypp"
    {ff_dbg_lookahead=(yychar!=YYEMPTY);(yyval.cinst) = ((yyvsp[(1) - (2)].cinst)+=(yyvsp[(2) - (2)].cexp));;}
    break;

  case 6:
#line 497 "lg.ypp"
    { (yyval.clist_id) = new ListOfId();;}
    break;

  case 7:
#line 498 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (1)].str)));;}
    break;

  case 8:
#line 499 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].cexp)));;}
    break;

  case 9:
#line 500 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,2> **>()));;}
    break;

  case 10:
#line 501 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,2> **>(),true));;}
    break;

  case 11:
#line 502 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,3> **>()));;}
    break;

  case 12:
#line 503 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,3> **>(),true));;}
    break;

  case 13:
#line 504 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,30> **>()));;}
    break;

  case 14:
#line 505 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,30> **>(),true));;}
    break;

  case 15:
#line 506 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,4> **>()));;}
    break;

  case 16:
#line 507 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,4> **>(),true));;}
    break;

  case 17:
#line 508 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,40> **>())); ;}
    break;

  case 18:
#line 509 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,20> **>())); ;}
    break;

  case 19:
#line 510 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,40> **>(),true)); ;}
    break;

  case 20:
#line 511 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,20> **>(),true)); ;}
    break;

  case 21:
#line 512 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,5> **>()));;}
    break;

  case 22:
#line 513 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,5> **>(),true));;}
    break;

  case 23:
#line 514 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,50> **>()));;}
    break;

  case 24:
#line 515 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,50> **>(),true));;}
    break;

  case 25:
#line 516 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),C_F0(),(yyvsp[(1) - (2)].type)->right()));;}
    break;

  case 26:
#line 517 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),C_F0(),(yyvsp[(1) - (3)].type),true));;}
    break;

  case 27:
#line 518 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (3)].clist_id)));;}
    break;

  case 28:
#line 519 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (5)].clist_id),true,true));;}
    break;

  case 29:
#line 520 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (4)].clist_id),true,false));;}
    break;

  case 30:
#line 521 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (3)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str)));;}
    break;

  case 31:
#line 522 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (5)].clist_id)));;}
    break;

  case 32:
#line 523 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (6)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (6)].clist_id),false,true));;}
    break;

  case 33:
#line 524 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (7)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (7)].clist_id),true,true));;}
    break;

  case 34:
#line 525 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (6)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (6)].clist_id),true,false));;}
    break;

  case 35:
#line 526 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (5)].str),(yyvsp[(5) - (5)].cexp)));;}
    break;

  case 36:
#line 527 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,2> **>()));;}
    break;

  case 37:
#line 528 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,2> **>(),true));;}
    break;

  case 38:
#line 529 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,3> **>()));;}
    break;

  case 39:
#line 530 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,3> **>(),true));;}
    break;

  case 40:
#line 531 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,4> **>()));;}
    break;

  case 41:
#line 532 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,4> **>(),true));;}
    break;

  case 42:
#line 533 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,5> **>()));;}
    break;

  case 43:
#line 534 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,5> **>(),true));;}
    break;

  case 44:
#line 535 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),C_F0(),(yyvsp[(3) - (4)].type)->right()));;}
    break;

  case 45:
#line 536 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),C_F0(),(yyvsp[(3) - (5)].type),true));;}
    break;

  case 46:
#line 539 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (1)].str)));;}
    break;

  case 47:
#line 540 "lg.ypp"
    { (yyval.clist_id)=(yyvsp[(1) - (3)].clist_id)  ; (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str)));;}
    break;

  case 58:
#line 548 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariable>((yyvsp[(1) - (1)].str),dcltype);;}
    break;

  case 59:
#line 549 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariable>((yyvsp[(1) - (3)].str),dcltype,(yyvsp[(3) - (3)].cexp));;}
    break;

  case 60:
#line 550 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariable>((yyvsp[(1) - (4)].str),dcltype,(yyvsp[(3) - (4)].args));(yyvsp[(3) - (4)].args).destroy();;}
    break;

  case 61:
#line 551 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 62:
#line 557 "lg.ypp"
    { (yyval.args)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 63:
#line 558 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 64:
#line 559 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 65:
#line 560 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 66:
#line 561 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 67:
#line 562 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 68:
#line 563 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 69:
#line 564 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 70:
#line 565 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 71:
#line 566 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 72:
#line 567 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 73:
#line 568 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 74:
#line 569 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 75:
#line 570 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 76:
#line 571 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 77:
#line 572 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 78:
#line 573 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 79:
#line 574 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 80:
#line 575 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 81:
#line 576 "lg.ypp"
    { (yyval.args)=make_pair<const char *,const C_F0>((const char *) (yyvsp[(1) - (3)].str),(C_F0) (yyvsp[(3) - (3)].cexp));;}
    break;

  case 82:
#line 577 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += (yyvsp[(3) - (3)].args)); (yyvsp[(3) - (3)].args).destroy(); ;}
    break;

  case 84:
#line 583 "lg.ypp"
    {(yyval.type)=TypeArray((yyvsp[(1) - (4)].type),(yyvsp[(3) - (4)].type));;}
    break;

  case 85:
#line 584 "lg.ypp"
    {(yyval.type)=TypeArray(TypeArray((yyvsp[(1) - (7)].type),(yyvsp[(3) - (7)].type)),(yyvsp[(6) - (7)].type));;}
    break;

  case 86:
#line 585 "lg.ypp"
    {(yyval.type)=TypeArray((yyvsp[(1) - (6)].type),(yyvsp[(3) - (6)].type),(yyvsp[(5) - (6)].type));;}
    break;

  case 87:
#line 586 "lg.ypp"
    {(yyval.type)=TypeArray(TypeArray((yyvsp[(1) - (9)].type),(yyvsp[(3) - (9)].type),(yyvsp[(5) - (9)].type)),(yyvsp[(8) - (9)].type));;}
    break;

  case 88:
#line 587 "lg.ypp"
    {(yyval.type)=TypeTemplate((yyvsp[(1) - (4)].type),(yyvsp[(3) - (4)].type));;}
    break;

  case 89:
#line 588 "lg.ypp"
    {(yyval.type)=TypeArray(TypeTemplate((yyvsp[(1) - (7)].type),(yyvsp[(3) - (7)].type)),(yyvsp[(6) - (7)].type));;}
    break;

  case 90:
#line 589 "lg.ypp"
    {(yyval.type)=TypeArray(TypeTemplate((yyvsp[(1) - (9)].type),(yyvsp[(3) - (9)].type)),(yyvsp[(6) - (9)].type),(yyvsp[(8) - (9)].type));;}
    break;

  case 91:
#line 593 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(1) - (1)].str),currentblock,fespacetype,fespacecomplex,fespacedim); ;}
    break;

  case 92:
#line 594 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(1) - (4)].str),currentblock,fespacetype,(yyvsp[(3) - (4)].cexp),fespacecomplex,fespacedim); ;}
    break;

  case 93:
#line 595 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(1) - (3)].str),currentblock,fespacetype,(yyvsp[(3) - (3)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 94:
#line 596 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(2) - (3)].clist_id),currentblock,fespacetype,fespacecomplex,fespacedim);;}
    break;

  case 95:
#line 597 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(2) - (6)].clist_id),currentblock,fespacetype,(yyvsp[(5) - (6)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 96:
#line 598 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(2) - (5)].clist_id),currentblock,fespacetype,(yyvsp[(5) - (5)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 97:
#line 602 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(1) - (4)].str),currentblock,fespacetype,(yyvsp[(3) - (4)].cexp),fespacecomplex,fespacedim); ;}
    break;

  case 98:
#line 603 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(2) - (6)].clist_id),currentblock,fespacetype,(yyvsp[(5) - (6)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 99:
#line 608 "lg.ypp"
    { fespacedim=2;;}
    break;

  case 100:
#line 609 "lg.ypp"
    { fespacedim=1;;}
    break;

  case 101:
#line 610 "lg.ypp"
    { fespacedim=3;;}
    break;

  case 102:
#line 611 "lg.ypp"
    { fespacedim=4;;}
    break;

  case 103:
#line 612 "lg.ypp"
    { fespacedim=5;;}
    break;

  case 104:
#line 613 "lg.ypp"
    { fespacedim=6;;}
    break;

  case 105:
#line 614 "lg.ypp"
    { fespacedim=7;;}
    break;

  case 106:
#line 615 "lg.ypp"
    { fespacedim = 40;;}
    break;

  case 107:
#line 616 "lg.ypp"
    { fespacedim = 20;;}
    break;

  case 108:
#line 617 "lg.ypp"
    { fespacedim = 30;;}
    break;

  case 109:
#line 618 "lg.ypp"
    { fespacedim = 50;;}
    break;

  case 110:
#line 621 "lg.ypp"
    {fespacecomplex=false;  fespacetype = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 111:
#line 622 "lg.ypp"
    {
             if ((yyvsp[(3) - (4)].type) != typevarreal && (yyvsp[(3) - (4)].type) != typevarcomplex) lgerror (" type of finite element <real> or <complex>");
             fespacecomplex=((yyvsp[(3) - (4)].type)==typevarcomplex);
             fespacetype = Find((yyvsp[(1) - (4)].str));;}
    break;

  case 112:
#line 627 "lg.ypp"
    {  (yyval.cexp) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 113:
#line 628 "lg.ypp"
    { (yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 114:
#line 630 "lg.ypp"
    {  (yyval.cexp) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 115:
#line 631 "lg.ypp"
    { (yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 116:
#line 633 "lg.ypp"
    { (yyval.cexp)=0;  (yyval.cexp) = (yyvsp[(2) - (2)].cexp);;}
    break;

  case 117:
#line 634 "lg.ypp"
    { (yyval.cexp)=0;  (yyval.cexp) = (yyvsp[(5) - (5)].cexp);;}
    break;

  case 118:
#line 637 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariableFES,KN<size_t>>((yyvsp[(1) - (4)].str),typeFESpace((yyvsp[(3) - (4)].args)),(yyvsp[(3) - (4)].args),dimFESpaceImage((yyvsp[(3) - (4)].args)));
     (yyvsp[(3) - (4)].args).destroy(); ;}
    break;

  case 119:
#line 640 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariableFES,KN<size_t>>((yyvsp[(1) - (3)].str),typeFESpace((yyvsp[(3) - (3)].args)),(yyvsp[(3) - (3)].args),dimFESpaceImage((yyvsp[(3) - (3)].args)));
     (yyvsp[(3) - (3)].args).destroy(); ;}
    break;

  case 121:
#line 645 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 122:
#line 648 "lg.ypp"
    {dcltype=(yyvsp[(1) - (1)].type);;}
    break;

  case 123:
#line 648 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(3) - (4)].cexp);;}
    break;

  case 124:
#line 649 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(2) - (3)].cexp);;}
    break;

  case 125:
#line 650 "lg.ypp"
    { (yyval.cexp)=(yyvsp[(1) - (2)].cexp);;}
    break;

  case 126:
#line 651 "lg.ypp"
    {(yyval.cexp)=currentblock->NewID((yyvsp[(1) - (5)].type),(yyvsp[(2) - (5)].str),(yyvsp[(4) - (5)].cexp));;}
    break;

  case 127:
#line 653 "lg.ypp"
    {   /* use the stack to store the prev return type*/
                      assert(kkembtype+1<nbembtype);
                      rettype[++kkembtype] = (yyvsp[(2) - (6)].type)->right();
                      routineinblock[kkembtype] = currentblock;
                      (yyvsp[(5) - (6)].routine)=new Routine((yyvsp[(1) - (6)].type),(yyvsp[(2) - (6)].type)->right(),(yyvsp[(3) - (6)].str),(yyvsp[(5) - (6)].clist_id),currentblock);
		      // routineinblock[kkembtype]->Add($3,"(",$<routine>5); //pas recursif pour l'instanat test  FH 27 dec 2008
                     // cout << " \n after new routine \n " << endl;
                      ;}
    break;

  case 128:
#line 662 "lg.ypp"
    { currentblock=(yyvsp[(5) - (10)].routine)->Set((yyvsp[(9) - (10)].cinst));
                       currentblock->Add((yyvsp[(3) - (10)].str),"(",(yyvsp[(5) - (10)].routine)); //pas recursif pour l'instant test  FH 27 dec 2008
                       kkembtype--;
                       (yyval.cexp)=0;

                        ;}
    break;

  case 129:
#line 669 "lg.ypp"
    {Block::open(currentblock); (yyvsp[(1) - (5)].type)->SetArgs((yyvsp[(4) - (5)].clist_id));;}
    break;

  case 130:
#line 671 "lg.ypp"
    {  //$<cinst>$=currentblock->close(currentblock);
                         // The destroy list is never evaluated for a one-expression
                         // function/varf body, so it is just dropped. (The original
                         // code did `$<cinst>$.setclose(...)` here, but $$ is the
                         // FUNCTION token, i.e. a *type* object, not a ListOfInst: it
                         // scribbled `atclose` over some field of that type, harmless
                         // only by luck of the ListOfInst layout.)
                         Block::snewclose(currentblock);
                         (yyval.cexp)=currentblock->NewID((yyvsp[(1) - (9)].type),(yyvsp[(2) - (9)].str),(yyvsp[(8) - (9)].cexp),*(yyvsp[(4) - (9)].clist_id));
                         delete (yyvsp[(4) - (9)].clist_id); //  FH 23032005
                         ;}
    break;

  case 131:
#line 684 "lg.ypp"
    {  Block::open(currentblock);;}
    break;

  case 132:
#line 685 "lg.ypp"
    { (yyval.endb)=Block::snewclose(currentblock);
//  $$=currentblock->close(currentblock);
;}
    break;

  case 133:
#line 689 "lg.ypp"
    {ffassert(inloopcount<sizeStackOfLoop);  // modif FH july 2005
                StackOfLoop[inloopcount++]=currentblock;;}
    break;

  case 134:
#line 691 "lg.ypp"
    {ffassert(inloopcount<sizeStackOfLoop);
                StackOfLoop[inloopcount++]=currentblock;;}
    break;

  case 135:
#line 695 "lg.ypp"
    {dcltype=(yyvsp[(1) - (1)].type); Block::open(currentblock);  ;}
    break;

  case 136:
#line 696 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(3) - (3)].cexp);;}
    break;

  case 137:
#line 698 "lg.ypp"
    { Block::open(currentblock);;}
    break;

  case 138:
#line 700 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (1)].str)));Block::open(currentblock); ;}
    break;

  case 139:
#line 701 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (3)].str)));(yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str)));Block::open(currentblock); ;}
    break;

  case 140:
#line 702 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (5)].str)));(yyval.clist_id)->push_back(UnId((yyvsp[(3) - (5)].str)));(yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str)));Block::open(currentblock); ;}
    break;

  case 141:
#line 704 "lg.ypp"
    {(yyval.cexp)=0;;}
    break;

  case 142:
#line 705 "lg.ypp"
    {zzzfff->input((yyvsp[(2) - (2)].str));(yyval.cexp)= 0; ;}
    break;

  case 143:
#line 706 "lg.ypp"
    {load((yyvsp[(2) - (2)].str));(yyval.cexp)= 0; ;}
    break;

  case 144:
#line 707 "lg.ypp"
    {(yyval.cexp)=currentblock->close(currentblock,Try((yyvsp[(3) - (5)].cinst),(yyvsp[(5) - (5)].cexp)));;}
    break;

  case 145:
#line 708 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(1) - (2)].cexp);;}
    break;

  case 146:
#line 709 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 147:
#line 711 "lg.ypp"
    {(yyvsp[(5) - (6)].cexp)=ForAll(currentblock,(yyvsp[(3) - (6)].clist_id),(yyvsp[(5) - (6)].cexp)); delete (yyvsp[(3) - (6)].clist_id); ;}
    break;

  case 148:
#line 712 "lg.ypp"
    {
                    inloopcount--;
                    (yyval.cexp)=Block::close(currentblock,C_F0(ForAll((yyvsp[(5) - (8)].cexp),(yyvsp[(8) - (8)].cexp))));
                 ;}
    break;

  case 149:
#line 716 "lg.ypp"
    {inloopcount--; (yyval.cexp)=For((yyvsp[(3) - (9)].cexp),(yyvsp[(5) - (9)].cexp),(yyvsp[(7) - (9)].cexp),(yyvsp[(9) - (9)].cexp));;}
    break;

  case 150:
#line 718 "lg.ypp"
    {inloopcount--;
                 (yyval.cexp)=Block::close(currentblock,C_F0(For((yyvsp[(3) - (9)].cexp),(yyvsp[(5) - (9)].cexp),(yyvsp[(7) - (9)].cexp),(yyvsp[(9) - (9)].cexp))));
                ;}
    break;

  case 151:
#line 721 "lg.ypp"
    {inloopcount--;(yyval.cexp)=While((yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 152:
#line 722 "lg.ypp"
    {(yyval.cexp)=FIf((yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 153:
#line 723 "lg.ypp"
    {(yyval.cexp)=FIf((yyvsp[(3) - (7)].cexp),(yyvsp[(5) - (7)].cexp),(yyvsp[(7) - (7)].cexp));;}
    break;

  case 154:
#line 724 "lg.ypp"
    { /* [[begin:]] [[end:]] */
             (yyvsp[(2) - (3)].cinst).setclose((yyvsp[(3) - (3)].endb));
             (yyval.cexp)=(yyvsp[(2) - (3)].cinst);
                    //  $$=C_F0(new E_block($2,$3),atype<void>());
         ;}
    break;

  case 155:
#line 729 "lg.ypp"
    { /* <<BORDER_ID>> */
                      (yyval.cexp)=0;currentblock->NewID(atype<const E_Border *>(),(yyvsp[(2) - (3)].str),C_F0(TheOperators,"[border]",(yyvsp[(3) - (3)].args)));;}
    break;

  case 156:
#line 731 "lg.ypp"
    {
                      (yyval.cexp)=0;currentblock->NewID(atype<const E_Border *>(),(yyvsp[(2) - (6)].str),C_F0(TheOperators,"[border]",(yyvsp[(4) - (6)].args)));;}
    break;

  case 157:
#line 734 "lg.ypp"
    {
                    if(inloopcount)
                      (yyval.cexp)= C_F0(new E_throw(E_exception::e_break),atype<void>());
                    else lgerror("break not in loop");;}
    break;

  case 158:
#line 738 "lg.ypp"
    {
                    if(inloopcount)
                        (yyval.cexp)= C_F0(new E_throw(E_exception::e_continue),atype<void>()) ;
                    else lgerror("continue not in loop");;}
    break;

  case 159:
#line 742 "lg.ypp"
    {
                    if (kkembtype>=0)
                      (yyval.cexp)= C_F0(new E_throw(E_exception::e_return,(rettype[kkembtype]->CastTo((yyvsp[(2) - (3)].cexp))).OnReturn()) ,atype<void>());
                     else lgerror(" return not in routine ");;}
    break;

  case 160:
#line 749 "lg.ypp"
    {(yyval.cexp) =  (yyvsp[(7) - (7)].cexp); ;}
    break;

  case 161:
#line 752 "lg.ypp"
    {
   Block::open(currentblock);
   (yyval.args) = currentblock->NewVar<LocalVariable>((yyvsp[(2) - (7)].str),atype<double*>());
   (yyval.args)+= (yyvsp[(4) - (7)].cexp);
   (yyval.args)+= (yyvsp[(6) - (7)].cexp);
   (yyval.args)+= currentblock->NewVar<LocalVariable>("IndexBorder",atype<long*>());;}
    break;

  case 162:
#line 760 "lg.ypp"
    {
    Block::open(currentblock);
    (yyval.args) = currentblock->NewVar<LocalVariable>((yyvsp[(2) - (9)].str),atype<double*>());
    (yyval.args)+= (yyvsp[(4) - (9)].cexp);
    (yyval.args)+= (yyvsp[(6) - (9)].cexp);
    (yyval.args)+= currentblock->NewVar<LocalVariable>((yyvsp[(8) - (9)].str),atype<long*>());;}
    break;

  case 163:
#line 768 "lg.ypp"
    {
    //currentblock->close(currentblock;);
   (yyval.args) = ((yyvsp[(1) - (2)].args) += currentblock->close(currentblock,(yyvsp[(2) - (2)].cexp)));
   ;}
    break;

  case 165:
#line 776 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 172:
#line 789 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 173:
#line 790 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"+=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 174:
#line 791 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"-=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 175:
#line 792 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"*=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 176:
#line 793 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"/=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 177:
#line 794 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,".*=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 178:
#line 795 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"./=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 180:
#line 801 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"?:",(yyvsp[(1) - (5)].cexp),(yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 181:
#line 802 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"::",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 182:
#line 803 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"::",(yyvsp[(1) - (5)].cexp),(yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 184:
#line 808 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 185:
#line 809 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 186:
#line 810 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 187:
#line 811 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 188:
#line 812 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 189:
#line 813 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 190:
#line 814 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 191:
#line 815 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 192:
#line 816 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 193:
#line 817 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 194:
#line 818 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 195:
#line 819 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 196:
#line 820 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 197:
#line 821 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 198:
#line 822 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 199:
#line 823 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 200:
#line 824 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 201:
#line 825 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 202:
#line 826 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 203:
#line 830 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 204:
#line 831 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,":");;}
    break;

  case 205:
#line 832 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,":",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 206:
#line 833 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,":",(yyvsp[(1) - (5)].cexp),(yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 207:
#line 838 "lg.ypp"
    {
      (yyval.args) = (yyvsp[(1) - (3)].cexp);
      (yyval.args) += (yyvsp[(3) - (3)].args); ;}
    break;

  case 208:
#line 842 "lg.ypp"
    {(yyval.args) = 0;;}
    break;

  case 209:
#line 843 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 210:
#line 844 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 211:
#line 845 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 212:
#line 846 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 213:
#line 847 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 214:
#line 848 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 215:
#line 849 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 216:
#line 850 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 217:
#line 851 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 218:
#line 852 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 219:
#line 853 "lg.ypp"
    {(yyval.args) = make_pair<const char *,const C_F0>((const char *) (yyvsp[(1) - (3)].str),(C_F0) (yyvsp[(3) - (3)].cexp));;}
    break;

  case 220:
#line 854 "lg.ypp"
    {(yyval.args) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 221:
#line 855 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 222:
#line 856 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 223:
#line 857 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 224:
#line 858 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 225:
#line 859 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 226:
#line 860 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 227:
#line 861 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 228:
#line 862 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 229:
#line 863 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 230:
#line 864 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 231:
#line 865 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += (yyvsp[(3) - (3)].cexp));;}
    break;

  case 232:
#line 868 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (5)].args)+= make_pair<const char *,const C_F0>((const char *)(yyvsp[(3) - (5)].str),(C_F0) (yyvsp[(5) - (5)].cexp)));;}
    break;

  case 233:
#line 871 "lg.ypp"
    {(yyval.args)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 234:
#line 872 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += (yyvsp[(3) - (3)].cexp));;}
    break;

  case 235:
#line 875 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 236:
#line 876 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 237:
#line 877 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 238:
#line 878 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 239:
#line 879 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 240:
#line 880 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 241:
#line 881 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 242:
#line 882 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 243:
#line 883 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 244:
#line 884 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 245:
#line 885 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 246:
#line 886 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 247:
#line 887 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 248:
#line 888 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 249:
#line 889 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 250:
#line 890 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 251:
#line 891 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 252:
#line 892 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 253:
#line 893 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 254:
#line 894 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 255:
#line 895 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 256:
#line 896 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 257:
#line 897 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 258:
#line 898 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 259:
#line 899 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 260:
#line 900 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 261:
#line 901 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 263:
#line 906 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(1) - (2)].oper),(yyvsp[(2) - (2)].cexp));;}
    break;

  case 265:
#line 911 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 266:
#line 912 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 268:
#line 917 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (2)].oper),(yyvsp[(1) - (2)].cexp));;}
    break;

  case 269:
#line 925 "lg.ypp"
    {(yyval.cexp)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 270:
#line 929 "lg.ypp"
    {(yyval.cexp)= CConstant((yyvsp[(1) - (1)].lnum));;}
    break;

  case 271:
#line 930 "lg.ypp"
    {(yyval.cexp)= CConstant((yyvsp[(1) - (1)].dnum));;}
    break;

  case 272:
#line 931 "lg.ypp"
    {(yyval.cexp)= CConstant(complex<double>(0,(yyvsp[(1) - (1)].dnum)));;}
    break;

  case 273:
#line 932 "lg.ypp"
    {(yyval.cexp)= CConstant<const char *>((yyvsp[(1) - (1)].str));;}
    break;

  case 274:
#line 937 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (4)].cexp),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args));;}
    break;

  case 275:
#line 939 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (4)].cexp),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].cexp));;}
    break;

  case 276:
#line 940 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (6)].cexp),(yyvsp[(2) - (6)].oper),(yyvsp[(3) - (6)].cexp),(yyvsp[(5) - (6)].cexp));;}
    break;

  case 277:
#line 941 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),"[]");;}
    break;

  case 278:
#line 942 "lg.ypp"
    { (yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 279:
#line 943 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 280:
#line 944 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 281:
#line 945 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 282:
#line 946 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 283:
#line 947 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 284:
#line 948 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 285:
#line 949 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 286:
#line 950 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 287:
#line 951 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 288:
#line 952 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 289:
#line 953 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 290:
#line 954 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 291:
#line 955 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 292:
#line 956 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 293:
#line 957 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 294:
#line 958 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 295:
#line 959 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 296:
#line 960 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 297:
#line 961 "lg.ypp"
    {(yyval.cexp)=C_F0(TheRightOperators,(yyvsp[(2) - (2)].oper),(yyvsp[(1) - (2)].cexp));;}
    break;

  case 298:
#line 962 "lg.ypp"
    {(yyval.cexp)=C_F0(TheRightOperators,(yyvsp[(2) - (2)].oper),(yyvsp[(1) - (2)].cexp));;}
    break;

  case 299:
#line 963 "lg.ypp"
    {
             if ((yyvsp[(1) - (4)].type)->right()->CastingFrom((yyvsp[(3) - (4)].cexp).left()) )
                (yyval.cexp)=(yyvsp[(1) - (4)].type)->right()->CastTo((yyvsp[(3) - (4)].cexp))  ;
             else { (yyval.cexp)=(yyvsp[(1) - (4)].type)->right()->Find("<--",basicAC_F0_wa((yyvsp[(3) - (4)].cexp)));
             if (!(yyval.cexp).left()) { cerr << " no wait to change " << (yyvsp[(3) - (4)].cexp).left()->right()->name() << " in " <<
                                        (yyvsp[(1) - (4)].type)->right()->name() << endl;
                                CompileError(" Error in type(exp) "); }
             }
            ;}
    break;

  case 300:
#line 972 "lg.ypp"
    {
           { (yyval.cexp)=(yyvsp[(1) - (4)].type)->right()->Find("<--",basicAC_F0_wa((yyvsp[(3) - (4)].args)));
           if (!(yyval.cexp).left()) { cerr << " no wait to change (args) in " <<
                                      (yyvsp[(1) - (4)].type)->right()->name() << endl;
                              CompileError(" Error in type(exp) "); }
           }
          ;}
    break;

  case 301:
#line 980 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(2) - (3)].cexp);;}
    break;

  case 302:
#line 981 "lg.ypp"
    { (yyval.cexp)=C_F0(TheOperators,"[]",(yyvsp[(2) - (3)].args));;}
    break;

  case 303:
#line 982 "lg.ypp"
    { (yyval.cexp)=C_F0(TheOperators,"<>",(yyvsp[(2) - (3)].args));;}
    break;

  case 304:
#line 983 "lg.ypp"
    { (yyval.cexp)=C_F0(TheOperators,"<>",(yyvsp[(1) - (1)].args));;}
    break;


/* Line 1267 of yacc.c.  */
#line 4093 "lg.tab.cpp"
      default: break;
    }
  YY_SYMBOL_PRINT ("-> $$ =", yyr1[yyn], &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);

  *++yyvsp = yyval;


  /* Now `shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */

  yyn = yyr1[yyn];

  yystate = yypgoto[yyn - YYNTOKENS] + *yyssp;
  if (0 <= yystate && yystate <= YYLAST && yycheck[yystate] == *yyssp)
    yystate = yytable[yystate];
  else
    yystate = yydefgoto[yyn - YYNTOKENS];

  goto yynewstate;


/*------------------------------------.
| yyerrlab -- here on detecting error |
`------------------------------------*/
yyerrlab:
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
#if ! YYERROR_VERBOSE
      yyerror (YY_("syntax error"));
#else
      {
	YYSIZE_T yysize = yysyntax_error (0, yystate, yychar);
	if (yymsg_alloc < yysize && yymsg_alloc < YYSTACK_ALLOC_MAXIMUM)
	  {
	    YYSIZE_T yyalloc = 2 * yysize;
	    if (! (yysize <= yyalloc && yyalloc <= YYSTACK_ALLOC_MAXIMUM))
	      yyalloc = YYSTACK_ALLOC_MAXIMUM;
	    if (yymsg != yymsgbuf)
	      YYSTACK_FREE (yymsg);
	    yymsg = (char *) YYSTACK_ALLOC (yyalloc);
	    if (yymsg)
	      yymsg_alloc = yyalloc;
	    else
	      {
		yymsg = yymsgbuf;
		yymsg_alloc = sizeof yymsgbuf;
	      }
	  }

	if (0 < yysize && yysize <= yymsg_alloc)
	  {
	    (void) yysyntax_error (yymsg, yystate, yychar);
	    yyerror (yymsg);
	  }
	else
	  {
	    yyerror (YY_("syntax error"));
	    if (yysize != 0)
	      goto yyexhaustedlab;
	  }
      }
#endif
    }



  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse look-ahead token after an
	 error, discard it.  */

      if (yychar <= YYEOF)
	{
	  /* Return failure if at end of input.  */
	  if (yychar == YYEOF)
	    YYABORT;
	}
      else
	{
	  yydestruct ("Error: discarding",
		      yytoken, &yylval);
	  yychar = YYEMPTY;
	}
    }

  /* Else will try to reuse look-ahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:

  /* Pacify compilers like GCC when the user code never invokes
     YYERROR and the label yyerrorlab therefore never appears in user
     code.  */
  if (/*CONSTCOND*/ 0)
     goto yyerrorlab;

  /* Do not reclaim the symbols of the rule which action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;	/* Each real token shifted decrements this.  */

  for (;;)
    {
      yyn = yypact[yystate];
      if (yyn != YYPACT_NINF)
	{
	  yyn += YYTERROR;
	  if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYTERROR)
	    {
	      yyn = yytable[yyn];
	      if (0 < yyn)
		break;
	    }
	}

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
	YYABORT;


      yydestruct ("Error: popping",
		  yystos[yystate], yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  if (yyn == YYFINAL)
    YYACCEPT;

  *++yyvsp = yylval;


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", yystos[yyn], yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturn;

/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturn;

#ifndef yyoverflow
/*-------------------------------------------------.
| yyexhaustedlab -- memory exhaustion comes here.  |
`-------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  /* Fall through.  */
#endif

yyreturn:
  if (yychar != YYEOF && yychar != YYEMPTY)
     yydestruct ("Cleanup: discarding lookahead",
		 yytoken, &yylval);
  /* Do not reclaim the symbols of the rule which action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
		  yystos[*yyssp], yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif
#if YYERROR_VERBOSE
  if (yymsg != yymsgbuf)
    YYSTACK_FREE (yymsg);
#endif
  /* Make sure YYID is used.  */
  return YYID (yyresult);
}


#line 987 "lg.ypp"



#include <fstream>
using namespace std;
void ForDebug();
void ForDebug()
{
  int i=0;
  i++;
}
//extern void ShowAlloc(const char *s, size_t lg);
//extern void ShowNbAlloc(const char *s);
void init_lgfem() ;
void init_lgmesh() ;
void init_lgmesh3() ;
void init_algo();
void msh3_Load_Init( ); //

bool withrgraphique = false;

/// <<Compile>> Called by mainff(). Activates the bison parser by calling yyparse()
int Compile()
{

  // see [[YYSTYPE]] [[yylval]] [[lglval]]
  extern   YYSTYPE *plglval;  // modif FH

  /// plglval is allocated at [[file:../fflib/global.cpp::plglval]]
  plglval = &lglval;

  int retvalue=0;

  // <<initialize_currentblock>>
  // pause()/debug console support (see AFunction.cpp OneOperatorPause,
  // ff_pauseNestedFather/ff_pauseNestedStack): when Compile() is called
  // recursively from inside a pause() breakpoint's E_pause::operator(), the
  // outer script's own currentblock has already been captured (and kept
  // alive -- see Block::keepAliveForPause) at the pause() call site. Opening
  // the new block as its CHILD (instead of resetting to a fresh root) lets
  // Find() resolve variables the user types at the pause prompt all the way
  // up through whatever was already declared at that point in the outer
  // script.
  extern Block *ff_pauseNestedFather;
  Block *ff_expectedClosedBlock = ff_pauseNestedFather; // "properly closed" means back to THIS, not always null
  currentblock = ff_pauseNestedFather; // nullptr in the normal (non-nested) case
  Block::open(currentblock);
  try {
    UnShowAlloc =0;

    retvalue=yyparse(); // grammar analysis starting from [[start_symbol]]

    if(retvalue==0){
      if(currentblock != ff_expectedClosedBlock)
        {retvalue=1; if(!mpirank) cerr <<  "Error:a block is not close" << endl; }
      else {
        if( verbosity  ) {
	      UnShowAlloc =1;
	      cerr << " CodeAlloc : nb ptr  "<< CodeAlloc::nb << ",  size :"  <<  CodeAlloc::lg
              << " mpirank: " <<mpirank <<  endl    ;
              extern   long npichon2d, npichon3d;
              extern   long npichon2d1, npichon3d1;
              if( npichon2d || npichon3d ) cout << " WARNING NUMBER bad SearchMethod cas in 2d: "
                 <<npichon2d << " int 3d "<< npichon3d << "(essai d2: " <<npichon2d1  <<" 3d: " << npichon3d1 <<" )"<< endl;
	      if(!mpirank) cerr <<  "Ok: Normal End" << endl;
	    }
      }
    }
  }

  catch (Error & e)
    {
      retvalue=e.errcode();
      if(mpirank ==0)
	cerr << "error " << e.what()
	     << "\n code = "<<  retvalue << " mpirank: " <<mpirank  << endl;
    }
  catch(std::ios_base::failure & e)
    {
      cerr << "std  catch io failure \n what : " << e.what() << endl;;
      cerr << " at exec line  " << TheCurrentLine << " mpirank: " <<mpirank  << endl;
    }
  catch(std::exception & e)
    {
      cerr << "std  catch exception \n what : " << e.what() << endl;;
      cerr << " at exec line  " << TheCurrentLine << " mpirank: " <<mpirank  << endl;

    }
  catch(...)
    {
      cerr << "Strange catch exception ???\n";
      cerr << " at exec line  " << TheCurrentLine << " mpirank: " <<mpirank << endl;
    }
  return retvalue;
}
static void SetcppIo()
{

#ifdef _WIN32XXXX
  freopen("conin$", "r", stdin);
  freopen("conout$", "w", stdout);
  using namespace __gnu_cxx;
  //  stdio_filebuf<char> * ccout = new stdio_filebuf<char>(stdout, std::ios_base::out);
  static  stdio_filebuf<char> ccout(stdout, std::ios_base::out);
  static  stdio_filebuf<char> ccin(stdin, std::ios_base::in);
   //stdio_filebuf<char> *ccin= new stdio_filebuf<char>(stdin, std::ios_base::in);

   cout.rdbuf(&ccout);
   cin.rdbuf(&ccin);
   cerr.rdbuf(&ccout);
   cout << " -- SetcppIo --" << endl;
#endif
   ios::sync_with_stdio();
}

// pour l'environement.
extern const char *  prognamearg;
extern  bool echo_edp;

/// <<mainff>> Called by [[file:mymain.cpp::mymain]] and calls [[Compile]] to run the FF language parser

int mainff (int  argc, char **argv)
{
#ifndef _WIN32
  	signal(SIGXCPU, signalCPUHandler);
	// ThePlotStream (see Graphics/getprog-unix.hpp) is a FILE* piped to an
	// external ffglut process via popen(). If the user closes/quits that
	// window, ffglut exits and the pipe's reader is gone; the *next* write
	// to ThePlotStream (another plot(), or just the final pclose() at
	// program end) then raises SIGPIPE. Nothing here ever installs a
	// SIGPIPE handler, so its default disposition -- terminate the whole
	// process outright, no message -- applies; that's easily mistaken for
	// the script having "resumed" when it actually just got killed
	// (reported while debugging pause()'s debug console, but this was
	// always a latent bug for plain scripts too: any plot() call after the
	// window was closed would silently kill the process the same way).
	// Ignoring SIGPIPE is the standard fix for pipe I/O to a child that can
	// exit at any time: the write then just fails with EPIPE instead.
	signal(SIGPIPE, SIG_IGN);
#endif
  signal(SIGINT, signalInterruptHandler); // Ctrl-C: halt like a pause() (POSIX and Windows)
  if(argc)
    prognamearg=argv[0];

 //   int vvold=verbosity;
  if(mpirank !=0) verbosity=0;

  // ALH - 14/10/8 - This breaks FFCS output redirection
#ifndef ENABLE_FFCS
  SetcppIo();
#endif

  GetEnvironment(); // [[file:~/ff/src/fflib/environment.cpp::GetEnvironment]]
//    vvold=verbosity;
  if(mpirank !=0) verbosity=0;
  //  size_t lg000;
 // ShowAlloc("begin main ",lg000);
  int retvalue=0;
   ff_atend(fingraphique);
   if (initparallele)initparallele(argc,argv);

  CPUcompileInit= CPUtime();
  withrgraphique = false;
   atexit(ForDebug);
//  AllFunctions::maptype  xlocal;
//  local=&xlocal;
  lexdebug = false;
  lgdebug = false;

  char *  cc= new char [1024];
  //  istream * ccin=0;
  if ( ! (getprog(cc,argc,argv) >0)  ) // [[file:~/ff/src/Graphics/getprog-unix.hpp::getprog]]
    {
      cout << "-- FreeFem++ v" << StrVersionNumber() << " (error parameter!)\n"  ;
      if(ThePlotStream) {ffapi::ff_pclose(ThePlotStream); ThePlotStream=0;}
      return 1;
    }

  if(verbosity && (mpirank==0)) {
      cout << "-- FreeFem++ v" << StrVersionNumber() << endl;
      cout << "   file : " << cc ;
      if(verbosity>1) cout << " " << " verbosity= " << verbosity ;
      if( typeofscript ) cout << " " << " Markdown = " << typeofscript;
      cout  << endl;
  }

    KN<String> karg(argc);
    for(int i=0;i< argc;++i)
	karg[i]=argv[i];
    pkarg= &karg;

    /// <<zzzfff>>
    zzzfff = Newlex(cout,echo_edp,pkarg);


/*
  ccin= new ifstream(cc);
  if (argc >1 && (ccin!=0) )
     ccin= new ifstream(argv[1]),throwassert(ccin);
  if (ccin!=0)
    zzzfff = new  mylex(*ccin,cout) ;
  else
    zzzfff = new  mylex(cin,cout) ;
*/
//  les motsclefs
   zzzfff->Add("include",INCLUDE);
   zzzfff->Add("load",LOAD);
   zzzfff->Add("while",WHILE);
   zzzfff->Add("for",FOR);
 //  zzzfff->Add("forall",FORALL);
   zzzfff->Add("if",IF);
   zzzfff->Add("else",ELSE);
   zzzfff->Add("end",ENDOFFILE);
   zzzfff->Add("break",BREAK);
   zzzfff->Add("continue",CONTINUE);
   zzzfff->Add("return",RETURN);
   zzzfff->Add("border",BORDER);
   zzzfff->Add("fespace",FESPACEID);
   zzzfff->Add("try",TRY);
   zzzfff->Add("catch",CATCH);
   zzzfff->Add("throw",THROW);
//   Init_map_type();
   if(verbosity>2 || ( (mpirank==0) && verbosity ) ) cout << " Load: ";
   callInitsFunct() ; //  init for dynamique libs ...
  // init_lgfem() ;
   init_lgmesh() ;
   init_lgmesh3() ;
   init_algo();

#ifdef HAVE_LIBARPACK
   init_eigenvalue();
#endif

   if(init_lgparallele)  init_lgparallele();
   msh3_Load_Init(); // Add msh3 lib !!! 
     //  callInitsFunct() ; //  init for dynamique libs ...

   if(verbosity>2 || ((mpirank==0)&& verbosity)  )  cout << endl;
  zzzfff->input(cc,typeofscript); // [[file:../fflib/lex.cpp::mylex_input_filename]]
  EnvironmentLoad(); // just before compile [[file:~/ff/src/fflib/environment.cpp::EnvironmentLoad]]

  retvalue= Compile(); // [[Compile]]
   // cout << " xxxxx " <<  retvalue << " " << ThePlotStream << endl;

  //if(end_parallele) end_parallele();
  ff_finalize();
  //  currentblock->close(currentblock).eval(thestack);
 // fingraphique();
  // FFCS: divert stream to FFCS
  if(ThePlotStream){
    ffapi::ff_pclose(ThePlotStream);
    ThePlotStream=0;
  }
  Destroylex( zzzfff);
  delete [] cc;
   // ClearMem();
  return retvalue;
}

/* FFCS: emacs configuration for this file */

/*!
 * Local Variables:
 * mode:antlr
 * ispell-local-dictionary:"british"
 * coding:utf-8
 * End:
 */

