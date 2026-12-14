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
     FESPACEL = 301,
     FESPACEDL = 302,
     VGFESPACE = 303,
     GFESPACE = 304,
     PLUSEQ = 305,
     MOINSEQ = 306,
     MULEQ = 307,
     DIVEQ = 308,
     DOTMULEQ = 309,
     DOTDIVEQ = 310,
     ARROW = 311,
     BORDER = 312,
     SOLVE = 313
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
#define FESPACEL 301
#define FESPACEDL 302
#define VGFESPACE 303
#define GFESPACE 304
#define PLUSEQ 305
#define MOINSEQ 306
#define MULEQ 307
#define DIVEQ 308
#define DOTMULEQ 309
#define DOTDIVEQ 310
#define ARROW 311
#define BORDER 312
#define SOLVE 313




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
#line 457 "lg.tab.cpp"
	YYSTYPE;
# define yystype YYSTYPE /* obsolescent; will be withdrawn */
# define YYSTYPE_IS_DECLARED 1
# define YYSTYPE_IS_TRIVIAL 1
#endif



/* Copy the second part of user declarations.  */


/* Line 216 of yacc.c.  */
#line 470 "lg.tab.cpp"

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
#define YYFINAL  124
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   1936

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  84
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  50
/* YYNRULES -- Number of rules.  */
#define YYNRULES  291
/* YYNRULES -- Number of states.  */
#define YYNSTATES  564

/* YYTRANSLATE(YYLEX) -- Bison symbol number corresponding to YYLEX.  */
#define YYUNDEFTOK  2
#define YYMAXUTOK   313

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
       2,     2,     2,     2,     2,     2,     2,     2,    82,    79,
      16,     6,    17,    83,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,    35,     2,    38,    31,    33,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,     2,     2,     2,     2,     2,     2,     2,
       2,     2,     2,    80,    10,    81,     2,     2,     2,     2,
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
      75,    76,    77,    78
};

#if YYDEBUG
/* YYPRHS[YYN] -- Index of the first RHS symbol of rule number YYN in
   YYRHS.  */
static const yytype_uint16 yyprhs[] =
{
       0,     0,     3,     6,     8,    10,    13,    14,    16,    20,
      23,    27,    30,    34,    37,    41,    44,    48,    51,    55,
      58,    62,    65,    69,    72,    76,    80,    86,    91,    95,
     101,   108,   116,   123,   129,   134,   140,   145,   151,   156,
     162,   167,   173,   178,   184,   186,   190,   192,   194,   196,
     198,   200,   202,   204,   206,   208,   210,   214,   219,   223,
     225,   228,   231,   234,   237,   240,   242,   244,   246,   248,
     250,   253,   255,   258,   260,   263,   265,   269,   273,   275,
     280,   288,   295,   305,   310,   318,   328,   330,   335,   339,
     343,   350,   356,   361,   368,   370,   372,   374,   376,   378,
     380,   382,   384,   386,   388,   390,   395,   397,   401,   403,
     407,   410,   416,   421,   425,   427,   431,   432,   437,   441,
     444,   450,   451,   462,   463,   473,   475,   477,   479,   481,
     482,   486,   488,   490,   494,   500,   502,   505,   508,   514,
     517,   519,   520,   529,   539,   549,   555,   561,   569,   573,
     577,   584,   587,   590,   594,   602,   610,   620,   623,   625,
     629,   631,   633,   635,   637,   639,   641,   645,   649,   653,
     657,   661,   665,   669,   671,   677,   681,   687,   689,   693,
     697,   701,   705,   709,   713,   717,   721,   725,   729,   733,
     737,   741,   745,   749,   753,   757,   761,   765,   767,   769,
     773,   779,   783,   784,   786,   788,   790,   792,   794,   796,
     798,   800,   802,   806,   808,   812,   816,   820,   824,   828,
     832,   836,   840,   844,   848,   854,   856,   860,   862,   864,
     866,   868,   870,   872,   874,   876,   880,   884,   888,   892,
     896,   900,   904,   908,   912,   916,   920,   924,   928,   932,
     936,   940,   942,   945,   947,   951,   955,   957,   960,   962,
     964,   966,   968,   970,   975,   980,   987,   991,   995,   999,
    1004,  1008,  1013,  1017,  1022,  1026,  1031,  1035,  1040,  1044,
    1049,  1053,  1058,  1062,  1067,  1070,  1073,  1078,  1083,  1087,
    1091,  1095
};

/* YYRHS -- A `-1'-separated list of the rules' RHS.  */
static const yytype_int16 yyrhs[] =
{
      85,     0,    -1,    86,    46,    -1,    87,    -1,   115,    -1,
      87,   115,    -1,    -1,    90,    -1,    90,     6,   122,    -1,
      60,    90,    -1,    60,    12,    90,    -1,    62,    90,    -1,
      62,    12,    90,    -1,    63,    90,    -1,    63,    12,    90,
      -1,    64,    90,    -1,    64,    12,    90,    -1,    65,    90,
      -1,    65,    12,    90,    -1,    66,    90,    -1,    66,    12,
      90,    -1,    67,    90,    -1,    67,    12,    90,    -1,    93,
      90,    -1,    93,    12,    90,    -1,    35,    88,    38,    -1,
      16,    35,    88,    38,    17,    -1,    16,    35,    88,    38,
      -1,    88,     5,    90,    -1,    88,     5,    35,    88,    38,
      -1,    88,     5,    35,    88,    38,    17,    -1,    88,     5,
      16,    35,    88,    38,    17,    -1,    88,     5,    16,    35,
      88,    38,    -1,    88,     5,    90,     6,   122,    -1,    88,
       5,    60,    90,    -1,    88,     5,    60,    12,    90,    -1,
      88,     5,    62,    90,    -1,    88,     5,    62,    12,    90,
      -1,    88,     5,    64,    90,    -1,    88,     5,    64,    12,
      90,    -1,    88,     5,    66,    90,    -1,    88,     5,    66,
      12,    90,    -1,    88,     5,    93,    90,    -1,    88,     5,
      93,    12,    90,    -1,    90,    -1,    89,     5,    90,    -1,
      42,    -1,    60,    -1,    62,    -1,    64,    -1,    66,    -1,
      61,    -1,    65,    -1,    63,    -1,    67,    -1,    90,    -1,
      90,     6,   122,    -1,    90,    34,    92,    37,    -1,    91,
       5,    91,    -1,   123,    -1,    60,    90,    -1,    61,    90,
      -1,    62,    90,    -1,    64,    90,    -1,    66,    90,    -1,
      60,    -1,    61,    -1,    62,    -1,    64,    -1,    66,    -1,
      65,    90,    -1,    65,    -1,    63,    90,    -1,    63,    -1,
      67,    90,    -1,    67,    -1,    90,     6,   123,    -1,    92,
       5,    92,    -1,    58,    -1,    58,    35,    58,    38,    -1,
      58,    35,    58,    38,    35,    58,    38,    -1,    58,    35,
      58,     5,    58,    38,    -1,    58,    35,    58,     5,    58,
      38,    35,    58,    38,    -1,    58,    16,    58,    17,    -1,
      58,    16,    58,    17,    35,    58,    38,    -1,    58,    16,
      58,    17,    35,    58,     5,    58,    38,    -1,    90,    -1,
      90,    35,   123,    38,    -1,    90,     6,   123,    -1,    35,
      89,    38,    -1,    35,    89,    38,    35,   123,    38,    -1,
      35,    89,    38,     6,   123,    -1,    90,    34,   123,    37,
      -1,    35,    89,    38,    34,   123,    37,    -1,    60,    -1,
      61,    -1,    62,    -1,    64,    -1,    66,    -1,    68,    -1,
      69,    -1,    65,    -1,    63,    -1,    67,    -1,    96,    -1,
      96,    16,    58,    17,    -1,    95,    -1,    98,     5,    95,
      -1,    94,    -1,    99,     5,    94,    -1,    97,    99,    -1,
      97,    35,    58,    38,    98,    -1,    90,    34,    92,    37,
      -1,    90,     6,    92,    -1,   101,    -1,   102,     5,   101,
      -1,    -1,    93,   104,    91,    79,    -1,    43,   102,    79,
      -1,   100,    79,    -1,    59,    90,     6,   120,    79,    -1,
      -1,    59,    93,    90,    34,    88,    37,   105,    80,    87,
      81,    -1,    -1,    59,    90,    34,    88,    37,   106,     6,
     122,    79,    -1,    80,    -1,    81,    -1,    50,    -1,    51,
      -1,    -1,    93,   112,    91,    -1,    55,    -1,    90,    -1,
      90,     5,    90,    -1,    90,     5,    90,     5,    90,    -1,
      79,    -1,    47,    45,    -1,    48,    45,    -1,   113,    80,
      87,    81,   117,    -1,   120,    79,    -1,   103,    -1,    -1,
     109,    35,   114,    82,   133,    38,   116,   115,    -1,   109,
      34,   120,    79,   120,    79,   120,    37,   115,    -1,   109,
      34,   111,    79,   120,    79,   120,    37,   115,    -1,   110,
      34,   120,    37,   115,    -1,     3,    34,   120,    37,   115,
      -1,     3,    34,   120,    37,   115,     4,   115,    -1,   107,
      87,   108,    -1,    77,    90,   119,    -1,    77,    90,    35,
     128,    38,    79,    -1,    52,    79,    -1,    53,    79,    -1,
      54,   120,    79,    -1,    56,    34,    36,    36,    36,    37,
     115,    -1,    34,    90,     6,   120,     5,   120,    37,    -1,
      34,    90,     6,   120,     5,   120,    79,    90,    37,    -1,
     118,   115,    -1,   122,    -1,   120,     5,   120,    -1,    21,
      -1,    20,    -1,    27,    -1,    29,    -1,    28,    -1,   123,
      -1,   123,     6,   122,    -1,   123,    70,   122,    -1,   123,
      71,   122,    -1,   123,    72,   122,    -1,   123,    73,   122,
      -1,   123,    74,   122,    -1,   123,    75,   122,    -1,   124,
      -1,   124,    83,   124,    82,   124,    -1,   124,    82,   124,
      -1,   124,    82,   124,    82,   124,    -1,   130,    -1,   124,
      22,   124,    -1,   124,    26,   124,    -1,   124,    25,   124,
      -1,   124,    23,   124,    -1,   124,    24,   124,    -1,   124,
      20,   124,    -1,   124,    21,   124,    -1,   124,     9,   124,
      -1,   124,     8,   124,    -1,   124,    12,   124,    -1,   124,
      13,   124,    -1,   124,    10,   124,    -1,   124,    11,   124,
      -1,   124,    16,   124,    -1,   124,    19,   124,    -1,   124,
      17,   124,    -1,   124,    18,   124,    -1,   124,    15,   124,
      -1,   124,    14,   124,    -1,   124,    -1,    82,    -1,   124,
      82,   124,    -1,   124,    82,   124,    82,   124,    -1,   125,
       5,   127,    -1,    -1,    60,    -1,    61,    -1,    62,    -1,
      64,    -1,    66,    -1,    67,    -1,    65,    -1,    63,    -1,
      68,    -1,    90,     6,   123,    -1,   125,    -1,   127,     5,
      60,    -1,   127,     5,    61,    -1,   127,     5,    62,    -1,
     127,     5,    64,    -1,   127,     5,    66,    -1,   127,     5,
      67,    -1,   127,     5,    65,    -1,   127,     5,    63,    -1,
     127,     5,    68,    -1,   127,     5,   125,    -1,   127,     5,
      90,     6,   123,    -1,   122,    -1,   128,     5,   122,    -1,
      60,    -1,    61,    -1,    62,    -1,    64,    -1,    66,    -1,
      67,    -1,    65,    -1,    63,    -1,   129,     5,    60,    -1,
     129,     5,    61,    -1,   129,     5,    62,    -1,   129,     5,
      64,    -1,   129,     5,    66,    -1,   129,     5,    67,    -1,
     129,     5,    65,    -1,   129,     5,    63,    -1,   129,    22,
      60,    -1,   129,    22,    61,    -1,   129,    22,    62,    -1,
     129,    22,    64,    -1,   129,    22,    66,    -1,   129,    22,
      65,    -1,   129,    22,    63,    -1,   129,    22,    67,    -1,
     131,    -1,   121,   131,    -1,   132,    -1,   132,    31,   130,
      -1,   132,    33,   130,    -1,   133,    -1,   133,    32,    -1,
      42,    -1,    39,    -1,    40,    -1,    41,    -1,    45,    -1,
     133,    34,   127,    37,    -1,   133,    35,   125,    38,    -1,
     133,    35,   125,     5,   125,    38,    -1,   133,    35,    38,
      -1,   133,    36,    90,    -1,    60,    36,    90,    -1,    60,
      34,   127,    37,    -1,    61,    36,    90,    -1,    61,    34,
     127,    37,    -1,    62,    36,    90,    -1,    62,    34,   127,
      37,    -1,    64,    36,    90,    -1,    64,    34,   127,    37,
      -1,    66,    36,    90,    -1,    66,    34,   127,    37,    -1,
      65,    36,    90,    -1,    65,    34,   127,    37,    -1,    63,
      36,    90,    -1,    63,    34,   127,    37,    -1,    67,    36,
      90,    -1,    67,    34,   127,    37,    -1,   133,    29,    -1,
     133,    28,    -1,    58,    34,   125,    37,    -1,    58,    34,
     126,    37,    -1,    34,   120,    37,    -1,    35,   128,    38,
      -1,    16,   129,    17,    -1,   129,    -1
};

/* YYRLINE[YYN] -- source line where rule number YYN was defined.  */
static const yytype_uint16 yyrline[] =
{
       0,   381,   381,   485,   489,   490,   496,   497,   498,   499,
     500,   501,   502,   503,   504,   505,   506,   507,   508,   509,
     510,   511,   512,   513,   514,   515,   516,   517,   518,   519,
     520,   521,   522,   523,   524,   525,   526,   527,   528,   529,
     530,   531,   532,   533,   536,   537,   542,   542,   542,   542,
     542,   542,   542,   542,   542,   545,   546,   547,   548,   554,
     555,   556,   557,   558,   559,   560,   561,   562,   563,   564,
     565,   566,   567,   568,   569,   570,   571,   572,   577,   578,
     579,   580,   581,   582,   583,   584,   588,   589,   590,   591,
     592,   593,   597,   598,   603,   604,   605,   606,   607,   608,
     609,   610,   611,   612,   615,   616,   621,   622,   624,   625,
     627,   628,   631,   634,   638,   639,   642,   642,   643,   644,
     645,   647,   646,   663,   662,   678,   679,   683,   685,   689,
     689,   692,   694,   695,   696,   698,   699,   700,   701,   702,
     703,   705,   704,   710,   711,   715,   716,   717,   718,   723,
     725,   728,   732,   736,   743,   746,   754,   762,   769,   770,
     774,   775,   776,   777,   778,   782,   783,   784,   785,   786,
     787,   788,   789,   794,   795,   796,   797,   801,   802,   803,
     804,   805,   806,   807,   808,   809,   810,   811,   812,   813,
     814,   815,   816,   817,   818,   819,   820,   824,   825,   826,
     827,   832,   836,   837,   838,   839,   840,   841,   842,   843,
     844,   845,   846,   847,   848,   849,   850,   851,   852,   853,
     854,   855,   856,   857,   860,   863,   864,   867,   868,   869,
     870,   871,   872,   873,   874,   875,   876,   877,   878,   879,
     880,   881,   882,   883,   884,   885,   886,   887,   888,   889,
     890,   894,   895,   899,   900,   901,   905,   906,   914,   918,
     919,   920,   921,   926,   928,   929,   930,   931,   932,   933,
     934,   935,   936,   937,   938,   939,   940,   941,   942,   943,
     944,   945,   946,   947,   948,   949,   950,   959,   967,   968,
     969,   970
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
  "FESPACEDS", "FESPACEL", "FESPACEDL", "VGFESPACE", "GFESPACE", "PLUSEQ",
  "MOINSEQ", "MULEQ", "DIVEQ", "DOTMULEQ", "DOTDIVEQ", "ARROW", "BORDER",
  "SOLVE", "';'", "'{'", "'}'", "':'", "'?'", "$accept", "start", "input",
  "instructions", "list_of_id_args", "list_of_id1", "id", "list_of_dcls",
  "parameters_list", "type_of_dcl", "ID_space", "ID_array_space",
  "fespace123", "fespace", "spaceIDa", "spaceIDb", "spaceIDs",
  "fespace_def", "fespace_def_list", "declaration", "@1", "@2", "@3",
  "begin", "end", "for_loop", "while_loop", "declaration_for", "@4", "try",
  "IDfor", "instruction", "@5", "catchs", "bornes", "border_expr", "Expr",
  "unop", "no_comma_expr", "no_set_expr", "no_ternary_expr",
  "sub_script_expr", "parameterstype", "parameters", "array", "FEarray",
  "unary_expr", "pow_expr", "primaryp", "primary", 0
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
     305,   306,   307,   308,   309,   310,   311,   312,   313,    59,
     123,   125,    58,    63
};
# endif

/* YYR1[YYN] -- Symbol number of symbol that rule YYN derives.  */
static const yytype_uint8 yyr1[] =
{
       0,    84,    85,    86,    87,    87,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    88,    88,    88,    88,    88,    88,
      88,    88,    88,    88,    89,    89,    90,    90,    90,    90,
      90,    90,    90,    90,    90,    91,    91,    91,    91,    92,
      92,    92,    92,    92,    92,    92,    92,    92,    92,    92,
      92,    92,    92,    92,    92,    92,    92,    92,    93,    93,
      93,    93,    93,    93,    93,    93,    94,    94,    94,    94,
      94,    94,    95,    95,    96,    96,    96,    96,    96,    96,
      96,    96,    96,    96,    97,    97,    98,    98,    99,    99,
     100,   100,   101,   101,   102,   102,   104,   103,   103,   103,
     103,   105,   103,   106,   103,   107,   108,   109,   110,   112,
     111,   113,   114,   114,   114,   115,   115,   115,   115,   115,
     115,   116,   115,   115,   115,   115,   115,   115,   115,   115,
     115,   115,   115,   115,   117,   118,   118,   119,   120,   120,
     121,   121,   121,   121,   121,   122,   122,   122,   122,   122,
     122,   122,   122,   123,   123,   123,   123,   124,   124,   124,
     124,   124,   124,   124,   124,   124,   124,   124,   124,   124,
     124,   124,   124,   124,   124,   124,   124,   125,   125,   125,
     125,   126,   127,   127,   127,   127,   127,   127,   127,   127,
     127,   127,   127,   127,   127,   127,   127,   127,   127,   127,
     127,   127,   127,   127,   127,   128,   128,   129,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   129,
     129,   129,   129,   129,   129,   129,   129,   129,   129,   129,
     129,   130,   130,   131,   131,   131,   132,   132,   133,   133,
     133,   133,   133,   133,   133,   133,   133,   133,   133,   133,
     133,   133,   133,   133,   133,   133,   133,   133,   133,   133,
     133,   133,   133,   133,   133,   133,   133,   133,   133,   133,
     133,   133
};

/* YYR2[YYN] -- Number of symbols composing right hand side of rule YYN.  */
static const yytype_uint8 yyr2[] =
{
       0,     2,     2,     1,     1,     2,     0,     1,     3,     2,
       3,     2,     3,     2,     3,     2,     3,     2,     3,     2,
       3,     2,     3,     2,     3,     3,     5,     4,     3,     5,
       6,     7,     6,     5,     4,     5,     4,     5,     4,     5,
       4,     5,     4,     5,     1,     3,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     4,     3,     1,
       2,     2,     2,     2,     2,     1,     1,     1,     1,     1,
       2,     1,     2,     1,     2,     1,     3,     3,     1,     4,
       7,     6,     9,     4,     7,     9,     1,     4,     3,     3,
       6,     5,     4,     6,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     4,     1,     3,     1,     3,
       2,     5,     4,     3,     1,     3,     0,     4,     3,     2,
       5,     0,    10,     0,     9,     1,     1,     1,     1,     0,
       3,     1,     1,     3,     5,     1,     2,     2,     5,     2,
       1,     0,     8,     9,     9,     5,     5,     7,     3,     3,
       6,     2,     2,     3,     7,     7,     9,     2,     1,     3,
       1,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     1,     5,     3,     5,     1,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     1,     1,     3,
       5,     3,     0,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     5,     1,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     1,     2,     1,     3,     3,     1,     2,     1,     1,
       1,     1,     1,     4,     4,     6,     3,     3,     3,     4,
       3,     4,     3,     4,     3,     4,     3,     4,     3,     4,
       3,     4,     3,     4,     2,     2,     4,     4,     3,     3,
       3,     1
};

/* YYDEFACT[STATE-NAME] -- Default rule to reduce with in state
   STATE-NUM when YYTABLE doesn't specify something else to do.  Zero
   means the default is an error.  */
static const yytype_uint16 yydefact[] =
{
       0,     0,     0,   161,   160,   162,   164,   163,     0,     0,
     259,   260,   261,   258,     0,   262,     0,     0,   127,   128,
       0,     0,     0,   131,    78,     0,   227,   228,   229,   234,
     230,   233,   231,   232,    99,   100,     0,   135,   125,     0,
       0,     3,   116,   104,     0,     0,   140,     0,     0,     0,
       0,     4,     0,     0,   158,   165,   173,   291,   177,   251,
     253,   256,     0,   227,   228,   229,   234,   230,   233,   231,
     232,     0,     0,   227,   228,   229,   234,   230,   233,   231,
     232,     0,   225,     0,    46,    47,    51,    48,    53,    49,
      52,    50,    54,     0,   114,     0,   136,   137,   151,   152,
       0,     0,     0,     0,    78,     0,     0,   202,     0,   202,
       0,   202,     0,   202,     0,   202,     0,   202,     0,   202,
       0,   202,     0,     0,     1,     2,     5,     0,     0,     0,
      86,   108,   110,   119,     0,     0,     0,     0,     0,     0,
     139,   252,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   285,   284,   257,   202,     0,     0,
       0,   290,   288,     0,   289,     0,     0,     0,   118,   153,
       0,   198,   197,     0,     0,     0,     0,     6,     0,   258,
     227,   228,   229,   234,   230,   233,   231,   232,   211,     0,
     213,     0,   268,     0,   270,     0,   272,     0,   280,     0,
     274,     0,   278,     0,   276,     0,   282,     0,     0,     0,
     149,    55,     0,     0,     0,     0,    44,     0,     0,     0,
     126,   148,   129,     0,     0,   132,     0,     0,     0,   159,
     166,   167,   168,   169,   170,   171,   172,   186,   185,   189,
     190,   187,   188,   196,   195,   191,   193,   194,   192,   183,
     184,   178,   181,   182,   180,   179,   175,     0,   235,   236,
     237,   242,   238,   241,   239,   240,   243,   244,   245,   249,
     246,   248,   247,   250,   254,   255,     0,   266,     0,   267,
       0,   226,   227,   228,   229,   234,   230,   233,   231,   232,
       0,   113,    59,     0,   115,    83,     0,   202,   286,   287,
       0,    79,     0,     0,     6,    47,    48,    53,    49,    52,
      50,    54,     0,     7,     0,     6,     0,     0,   269,   271,
     273,   281,   275,   279,   277,   283,     0,     0,   157,     0,
       0,     0,   117,   105,     0,     0,    89,    88,     0,     0,
     109,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     263,     0,   264,   146,    60,    61,    62,    72,    63,    70,
      64,    74,     0,     0,   112,     0,   199,   201,     0,     0,
     120,     6,     0,     0,     9,     0,    11,     0,    13,     0,
      15,     0,    17,     0,    19,     0,    21,     0,   123,     0,
       0,    23,     0,   212,   227,   228,   229,   234,   230,   233,
     231,   232,   222,     0,   223,     0,     0,    56,     0,    58,
       0,     0,   106,   111,    45,     0,     0,    87,   130,     0,
       0,   133,     0,   145,     0,   138,   176,   174,     0,     0,
      76,    77,     0,     0,    81,     0,     0,    25,    10,    12,
      14,    16,    18,    20,    22,     0,     6,    47,    48,    49,
      50,    28,     0,     0,     8,    24,   121,     0,     0,   150,
      57,     0,     0,     0,    91,     0,     0,     0,     0,   141,
       0,   265,   147,     0,    84,   200,     0,    80,    27,     6,
       0,     0,    34,     0,    36,     0,    38,     0,    40,     0,
       0,    42,     0,     0,   224,     0,     0,     0,   107,    90,
       0,     0,   134,     0,     0,     0,     0,    26,     0,    29,
      35,    37,    39,    41,    33,    43,     0,     0,   159,     0,
      92,     0,     0,   142,     0,    85,    82,    32,    30,   124,
       0,   155,     0,     0,   144,   143,     0,    31,   122,     0,
      93,     0,   156,   154
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
      -1,    39,    40,    41,   332,   235,   209,   232,   311,    42,
     131,   432,    43,    44,   433,   132,    45,    94,    95,    46,
     127,   513,   473,    47,   241,    48,    49,   243,   361,    50,
     246,    51,   523,   445,   229,   230,    52,    53,    54,    55,
      56,   210,   194,   211,    83,    57,    58,    59,    60,    61
};

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
#define YYPACT_NINF -318
static const yytype_int16 yypact[] =
{
     690,   -20,   938,  -318,  -318,  -318,  -318,  -318,  1422,  1422,
    -318,  -318,  -318,  -318,  1786,  -318,   -13,     3,  -318,  -318,
     -51,    18,  1422,  -318,   308,  1760,  1410,  1462,  1578,  1592,
    1630,  1644,  1682,  1696,  -318,  -318,  1786,  -318,  -318,   109,
      89,   690,  -318,   135,   793,    78,  -318,   690,   274,   182,
      84,  -318,    11,  1540,  -318,    75,   412,   253,  -318,  -318,
     130,   546,  1422,  -318,  -318,  -318,  -318,  -318,  -318,  -318,
    -318,   383,   187,   262,   312,   315,   339,   342,   346,   350,
     358,    13,  -318,    15,  -318,  -318,  -318,  -318,  -318,  -318,
    -318,  -318,  -318,    20,  -318,    28,  -318,  -318,  -318,  -318,
      31,   166,  1242,   188,   206,    99,  1786,  1078,  1786,  1078,
    1786,  1078,  1786,  1078,  1786,  1078,  1786,  1078,  1786,  1078,
    1786,  1078,  1786,   304,  -318,  -318,  -318,  1786,   194,  1774,
      76,  -318,   177,  -318,   489,  1474,  1786,  1422,   690,  1422,
    -318,  -318,  1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,
    1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,
    1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,  1422,
    1172,  1869,  1422,  1422,  -318,  -318,  -318,  1078,  1134,  1786,
      94,  -318,  -318,  1422,  -318,  1526,  1526,  1786,  -318,  -318,
     263,  -318,   763,   129,   246,    47,  1422,  1734,   252,   299,
     181,   214,   223,   248,   267,   294,   328,   361,  -318,   326,
    -318,   131,  -318,   147,  -318,   148,  -318,   154,  -318,   164,
    -318,   174,  -318,   203,  -318,   233,  -318,  1786,  1422,   690,
    -318,   171,    33,   318,   322,    51,  -318,  1422,  1422,   805,
    -318,  -318,  -318,   289,    35,   367,   325,   234,   556,  -318,
    -318,  -318,  -318,  -318,  -318,  -318,  -318,  1863,  1863,  1878,
    1878,  1891,  1891,  1902,  1902,   740,   740,   740,   740,   538,
     538,  -318,  -318,  -318,  -318,  -318,   782,   801,  -318,  -318,
    -318,  -318,  -318,  -318,  -318,  -318,  -318,  -318,  -318,  -318,
    -318,  -318,  -318,  -318,  -318,  -318,   240,  -318,    79,  -318,
     690,  -318,   170,   869,   903,   913,   947,   981,   991,  1025,
     397,  -318,  -318,   269,  -318,   371,  1422,  1078,  -318,  -318,
     351,   373,    37,   377,  1734,   132,   202,   399,  1066,  1122,
    1230,  1268,   282,   409,  1276,  1734,  1422,  1186,  -318,  -318,
    -318,  -318,  -318,  -318,  -318,  -318,   411,    81,  -318,  1422,
    1526,  1786,  -318,  -318,  1353,  1786,   175,  -318,   381,  1786,
    -318,  1786,  1422,  1422,  1786,  1540,   690,   387,  1422,  1422,
    -318,  1242,  -318,   444,  -318,  -318,  -318,  -318,  -318,  -318,
    -318,  -318,  1422,  1526,  -318,   392,   876,   446,   419,   414,
    -318,  1734,    86,  1786,  -318,  1786,  -318,  1786,  -318,  1786,
    -318,  1786,  -318,  1786,  -318,  1786,  -318,  1748,  -318,  1422,
    1786,  -318,   317,  -318,   365,   408,   434,   441,   843,   907,
     920,   954,  -318,   461,  -318,  1422,   394,  -318,   320,  -318,
    1786,   442,  -318,   476,  -318,  1422,  1422,  -318,   478,    41,
      44,   481,   803,  -318,   454,  -318,  1846,  1846,   452,   690,
    -318,  -318,    88,  1422,   462,   460,   116,  -318,  -318,  -318,
    -318,  -318,  -318,  -318,  -318,   464,  1734,  1302,  1310,  1336,
    1344,   495,  1370,   500,  -318,  -318,  -318,  1422,   507,  -318,
    -318,   120,  1422,  1353,  -318,   475,  1422,  1422,  1786,  -318,
     479,  -318,  -318,   456,  -318,  1846,   463,  -318,   502,  1734,
     122,  1786,  -318,  1786,  -318,  1786,  -318,  1786,  -318,  1422,
    1786,  -318,  1422,   440,  -318,  1422,   491,   490,  -318,  -318,
     321,   324,  -318,   690,   497,   488,   508,  -318,   124,   518,
    -318,  -318,  -318,  -318,  -318,  -318,   466,   690,   -28,  1422,
    -318,   690,   690,  -318,   529,  -318,  -318,   550,  -318,  -318,
     623,  -318,  1786,   534,  -318,  -318,   536,  -318,  -318,   542,
    -318,   690,  -318,  -318
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
    -318,  -318,  -318,   -37,  -311,   156,   -14,  -317,  -183,   -17,
     348,   105,  -318,  -318,  -318,  -318,  -318,   402,  -318,  -318,
    -318,  -318,  -318,  -318,  -318,  -318,  -318,  -318,  -318,  -318,
    -318,   -39,  -318,  -318,  -318,  -318,    -7,  -318,    -5,  -180,
     -90,   -95,  -318,   -74,   364,   591,   180,   541,  -318,   235
};

/* YYTABLE[YYPACT[STATE-NUM]].  What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule which
   number is the opposite.  If zero, do what YYDEFACT says.
   If YYTABLE_NINF, syntax error.  */
#define YYTABLE_NINF -222
static const yytype_int16 yytable[] =
{
      93,    81,   126,   313,    82,   312,   312,   193,   106,   551,
     134,   105,   192,   392,    62,   100,   139,   192,   139,   192,
     183,   192,   123,   192,   412,   192,   185,   192,    98,   192,
     130,   192,    96,   187,   429,   213,   139,   215,   351,   217,
     139,   219,   139,   221,   438,   223,   139,   225,    97,   139,
     182,   552,   320,   184,   186,   180,   355,   357,   358,   257,
     258,   259,   260,   261,   262,   263,   264,   265,   266,   267,
     268,   269,   270,   271,   272,   273,   274,   275,   276,   277,
     456,   142,   237,   298,   371,   321,   183,   192,   192,   356,
     140,   407,   198,   493,   212,   126,   214,    99,   216,   139,
     218,   248,   220,   296,   222,   196,   224,   188,   226,   124,
     189,   238,   352,   231,   363,   236,   390,   372,   242,   426,
     486,   407,   245,   487,   457,   355,   494,   407,   244,   407,
     247,   300,   249,   197,   317,   125,   337,   250,   251,   252,
     253,   254,   255,   256,   393,   143,   144,   145,   146,   147,
     148,   128,   337,   337,   498,   500,   413,   133,   516,   337,
     529,   172,   547,   173,   138,   299,   318,   428,   338,   337,
     312,   310,   310,    93,    84,   -65,   -47,   349,   301,   337,
     334,   435,   239,   333,   339,   340,  -203,   -47,   528,   322,
     348,   341,    85,    86,    87,    88,    89,    90,    91,    92,
     451,   342,   450,   312,   107,   350,   108,   -65,   337,   126,
     436,   343,    84,   346,   395,   107,   137,   108,  -203,  -204,
     -51,   102,   101,    82,   190,   130,   386,   192,  -205,   -48,
      85,    86,    87,    88,    89,    90,    91,    92,   337,   139,
     344,   103,   424,   387,    84,   337,   195,   192,   109,   -65,
     110,  -204,   233,  -210,   -53,   484,   485,   111,   170,   112,
    -205,   373,    85,    86,    87,    88,    89,    90,    91,    92,
     345,   366,  -206,   -49,   383,   171,   448,   370,   446,   447,
     315,   192,   113,   319,   114,  -210,   335,   407,   374,   375,
     376,   377,   378,   379,   380,   381,   107,   514,   108,  -209,
     -52,   115,   517,   116,  -206,   -46,   384,   334,   135,   136,
     333,   394,   396,   398,   400,   402,   404,   406,   334,   408,
     411,   333,   407,   423,   101,   383,   139,   443,   117,   139,
     118,  -209,   336,  -207,   -50,   353,   310,   231,   227,   228,
     431,   434,   102,   103,   427,   236,   109,   231,   110,   111,
     441,   112,   294,   295,   476,   439,   440,   480,   541,   553,
     354,   542,   119,   495,   120,  -207,  -208,   -54,   362,   310,
    -214,   -47,   364,   113,   334,   114,   115,   333,   116,   458,
     117,   459,   118,   460,   119,   461,   120,   462,   170,   463,
     472,   464,   121,   471,   122,   121,   475,   122,  -208,   107,
     181,   108,  -214,   382,   474,   171,   385,   365,   389,   388,
     492,   397,   391,  -215,   -51,   409,   236,   425,   478,   437,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,   166,   167,  -216,
     -48,    84,   109,   444,   110,  -215,  -221,   -53,   449,   334,
     452,   337,   333,   502,   504,   506,   508,   454,   511,    85,
      86,    87,    88,    89,    90,    91,    92,   477,   111,   431,
     112,  -216,   455,   479,   522,   113,   482,   114,  -221,   520,
     521,   483,   334,   351,   543,   333,   488,   530,   490,   531,
     491,   532,     1,   533,   168,   169,   535,   496,   497,   499,
     550,   509,   554,   555,   534,     2,   512,   536,   538,     3,
       4,   126,   515,   519,   525,   524,     5,     6,     7,   527,
     537,   526,   563,     8,     9,   539,   545,   540,    10,    11,
      12,    13,    14,   544,    15,   548,    16,    17,   559,    18,
      19,    20,    21,    22,    23,   549,   546,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,     1,
     163,   164,   165,   166,   167,   556,    36,   557,    37,    38,
     240,   560,     2,   561,   174,   175,     3,     4,   176,   562,
     177,   178,   179,     5,     6,     7,   481,   360,   518,   314,
       8,     9,   347,    71,   141,    10,    11,    12,    13,    14,
     442,    15,     0,    16,    17,     0,    18,    19,    20,    21,
      22,    23,     0,     0,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,     1,     0,     0,     0,
       0,     0,     0,    36,     0,    37,    38,   367,     0,     2,
       0,     0,     0,     3,     4,     0,     0,     0,     0,     0,
       5,     6,     7,     0,     0,     0,     0,     8,     9,     0,
       0,     0,    10,    11,    12,    13,    14,     0,    15,     0,
      16,    17,     0,    18,    19,    20,    21,    22,    23,     0,
       0,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,     1,     0,     0,     0,     0,     0,     0,
      36,     0,    37,    38,   558,     0,     2,     0,     0,     0,
       3,     4,     0,     0,     0,     0,     0,     5,     6,     7,
       0,     0,     0,     0,     8,     9,     0,     0,     0,    10,
      11,    12,    13,    14,     0,    15,     0,    16,    17,     0,
      18,    19,    20,    21,    22,    23,     0,     0,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
     161,   162,   163,   164,   165,   166,   167,    36,     0,    37,
      38,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   129,     0,
       0,   174,   175,     0,     0,    84,     0,   177,   178,   179,
     359,   489,     0,     0,     0,   316,     0,    84,  -217,   -49,
       0,     0,     0,    85,    86,    87,    88,    89,    90,    91,
      92,     0,     0,     0,   368,    85,    86,    87,    88,    89,
      90,    91,    92,     0,   -66,   -51,     0,   115,     0,   116,
    -217,     0,     0,   369,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   109,     0,   110,   -66,     0,   -67,   -48,
       0,    84,  -220,   -52,     0,     0,     0,     0,   -73,   -53,
       0,     0,     0,     0,     0,  -218,   -50,     0,     0,    85,
      86,    87,    88,    89,    90,    91,    92,   111,     0,   112,
     -67,   117,     0,   118,  -220,    84,     0,   113,   -66,   114,
     -73,     0,   -68,   -49,   119,    84,   120,  -218,   453,  -219,
     -54,     0,     0,    85,    86,    87,    88,    89,    90,    91,
      92,     0,     0,    85,    86,    87,    88,    89,    90,    91,
      92,   115,   -67,   116,   -68,     0,   -71,   -52,   121,    84,
     122,  -219,   -73,     0,     0,     0,   -69,   -50,    63,    64,
      65,    66,    67,    68,    69,    70,     0,    85,    86,    87,
      88,    89,    90,    91,    92,   117,     0,   118,   -71,     0,
       0,     0,     0,    84,     0,   119,   -68,   120,   -69,     0,
     -75,   -54,     0,    84,     0,     0,     0,     0,     0,     0,
       0,    85,    86,    87,    88,    89,    90,    91,    92,     0,
       0,    85,    86,    87,    88,    89,    90,    91,    92,   121,
     -71,   122,   -75,     0,     0,     0,     0,    84,     0,     0,
     -69,     0,     0,     0,     0,     0,     0,     0,   399,     0,
       0,     0,     0,     0,     0,    85,    86,    87,    88,    89,
      90,    91,    92,     0,     2,     0,     0,     0,     3,     4,
       0,     0,     0,     0,   -75,     5,     6,     7,    84,     0,
       0,     0,     8,     9,     0,     0,     0,    10,    11,    12,
     199,     0,     0,    15,     0,     0,    85,    86,    87,    88,
      89,    90,    91,    92,   401,     0,    72,     0,   200,   201,
     202,   203,   204,   205,   206,   207,   208,     0,     0,     0,
       2,     0,     0,     0,     3,     4,     0,     0,     0,     0,
     191,     5,     6,     7,    84,     0,     0,     0,     8,     9,
       0,     0,   297,    10,    11,    12,    13,     0,     0,    15,
       0,     0,    85,    86,    87,    88,    89,    90,    91,    92,
       0,     0,    72,     0,    73,    74,    75,    76,    77,    78,
      79,    80,     2,     0,     0,     0,     3,     4,     0,     0,
       0,     0,     0,     5,     6,     7,   191,     0,     0,     0,
       8,     9,     0,     0,     0,    10,    11,    12,   199,     0,
       0,    15,   278,   279,   280,   281,   282,   283,   284,   285,
       0,     0,   403,     0,    72,     0,   414,   415,   416,   417,
     418,   419,   420,   421,   422,     0,     0,     0,     2,     0,
       0,     0,     3,     4,     0,     0,     0,     0,   191,     5,
       6,     7,    84,     0,     0,     0,     8,     9,     0,     0,
     405,    10,    11,    12,    13,     0,     0,    15,   410,     0,
      85,    86,    87,    88,    89,    90,    91,    92,     0,     0,
      72,     0,    73,    74,    75,    76,    77,    78,    79,    80,
      84,     0,     0,     0,   501,     0,     0,     0,    84,     0,
       0,     0,   503,     0,   191,     0,     0,     0,    85,    86,
      87,    88,    89,    90,    91,    92,    85,    86,    87,    88,
      89,    90,    91,    92,    84,     0,     0,     0,   505,     0,
       0,     0,    84,     0,     0,     0,   507,     0,     0,     0,
       0,     0,    85,    86,    87,    88,    89,    90,    91,    92,
      85,    86,    87,    88,    89,    90,    91,    92,    84,     0,
       0,     0,   510,     0,     0,     0,    84,     0,   430,     0,
       0,     0,     0,     0,     0,    84,    85,    86,    87,    88,
      89,    90,    91,    92,    85,    86,    87,    88,    89,    90,
      91,    92,    84,    85,    86,    87,    88,    89,    90,    91,
      92,     0,     0,     0,     0,     0,   -94,     0,     0,     0,
      85,    86,    87,    88,    89,    90,    91,    92,     2,     0,
       0,     0,     3,     4,   107,   -94,   108,     0,     0,     5,
       6,     7,   -94,     0,     0,     0,     8,     9,     0,     0,
       0,    10,    11,    12,    13,     0,     0,    15,     0,     0,
     -94,   -94,   -94,   -94,   -94,   -94,   -94,   -94,   -95,     0,
      72,     0,    73,    74,    75,    76,    77,    78,    79,    80,
       2,     0,     0,     0,     3,     4,   109,   -95,   110,     0,
       0,     5,     6,     7,   -95,     0,     0,     0,     8,     9,
       0,     0,     0,    10,    11,    12,    13,     0,     0,    15,
       0,     0,   -95,   -95,   -95,   -95,   -95,   -95,   -95,   -95,
       0,     0,    24,     0,    73,    74,    75,    76,    77,    78,
      79,    80,     2,     0,     0,     0,     3,     4,     0,     0,
       0,     0,     0,     5,     6,     7,     2,     0,     0,     0,
       8,     9,     0,     0,     0,    10,    11,    12,   199,     0,
       0,    15,     0,     0,     8,     9,     0,     0,     0,    10,
      11,    12,    13,     0,    72,    15,   302,   303,   304,   305,
     306,   307,   308,   309,   -96,     0,     0,     0,    72,     0,
      73,    74,    75,    76,    77,    78,    79,    80,  -102,     0,
       0,     0,   111,   -96,   112,     0,     0,     0,     0,     0,
     -96,     0,     0,     0,     0,     0,   113,  -102,   114,     0,
       0,     0,     0,     0,  -102,     0,     0,     0,   -96,   -96,
     -96,   -96,   -96,   -96,   -96,   -96,   -97,     0,     0,     0,
       0,     0,  -102,  -102,  -102,  -102,  -102,  -102,  -102,  -102,
    -101,     0,     0,     0,   115,   -97,   116,     0,     0,     0,
       0,     0,   -97,     0,     0,     0,     0,     0,   117,  -101,
     118,     0,     0,     0,     0,     0,  -101,     0,     0,     0,
     -97,   -97,   -97,   -97,   -97,   -97,   -97,   -97,   -98,     0,
       0,     0,     0,     0,  -101,  -101,  -101,  -101,  -101,  -101,
    -101,  -101,  -103,     0,     0,     0,   119,   -98,   120,     0,
       0,     0,     0,     0,   -98,     0,     0,     0,     0,     0,
     121,  -103,   122,     0,     0,     0,     0,     0,  -103,     0,
       0,     0,   -98,   -98,   -98,   -98,   -98,   -98,   -98,   -98,
     323,     0,     0,     0,     0,     0,  -103,  -103,  -103,  -103,
    -103,  -103,  -103,  -103,   465,     0,     0,     0,     0,   324,
       0,     0,     0,     0,     0,     0,    84,     0,     0,     0,
       0,     0,     0,   466,     0,     0,     0,     0,     0,     0,
      84,     0,   104,     0,   325,    86,   326,   327,   328,   329,
     330,   331,    84,     0,     0,     0,   104,     0,   467,    86,
     468,    88,   469,    90,   470,    92,    84,     0,   104,     0,
      85,    86,    87,    88,    89,    90,    91,    92,    84,     0,
       0,     0,   234,     0,    85,    86,    87,    88,    89,    90,
      91,    92,     0,     0,     0,     0,    85,    86,    87,    88,
      89,    90,    91,    92,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,   159,   160,   161,   162,   163,   164,
     165,   166,   167,   151,   152,   153,   154,   155,   156,   157,
     158,   159,   160,   161,   162,   163,   164,   165,   166,   167,
     153,   154,   155,   156,   157,   158,   159,   160,   161,   162,
     163,   164,   165,   166,   167,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   157,   158,
     159,   160,   161,   162,   163,   164,   165,   166,   167,   286,
     287,   288,   289,   290,   291,   292,   293
};

static const yytype_int16 yycheck[] =
{
      14,     8,    41,   186,     9,   185,   186,   102,    25,    37,
      47,    25,   102,   324,    34,    22,     5,   107,     5,   109,
       5,   111,    36,   113,   335,   115,     6,   117,    79,   119,
      44,   121,    45,     5,   351,   109,     5,   111,     5,   113,
       5,   115,     5,   117,   361,   119,     5,   121,    45,     5,
      37,    79,     5,    38,    34,    62,     5,   237,   238,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
     160,   161,   162,   163,   164,   165,   166,   167,   168,   169,
     391,     6,     6,   178,     5,    38,     5,   177,   178,    38,
      79,     5,   106,     5,   108,   134,   110,    79,   112,     5,
     114,   138,   116,   177,   118,     6,   120,    79,   122,     0,
      79,    35,    79,   127,    79,   129,    79,    38,   135,    38,
      79,     5,   136,    79,    38,     5,    38,     5,   135,     5,
     137,    37,   139,    34,     5,    46,     5,   142,   143,   144,
     145,   146,   147,   148,    12,    70,    71,    72,    73,    74,
      75,    16,     5,     5,    38,   466,   336,    79,    38,     5,
      38,    31,    38,    33,    80,   179,    37,   350,    37,     5,
     350,   185,   186,   187,    42,     5,     6,     6,   183,     5,
     197,     6,     5,   197,    37,    37,     5,     6,   499,   196,
     229,    37,    60,    61,    62,    63,    64,    65,    66,    67,
     383,    37,   382,   383,    34,    34,    36,    37,     5,   248,
      35,    37,    42,   227,    12,    34,    34,    36,    37,     5,
       6,    34,    16,   228,    58,   239,   316,   317,     5,     6,
      60,    61,    62,    63,    64,    65,    66,    67,     5,     5,
      37,    35,   337,   317,    42,     5,    58,   337,    34,    79,
      36,    37,    58,     5,     6,   435,   436,    34,     5,    36,
      37,   300,    60,    61,    62,    63,    64,    65,    66,    67,
      37,    37,     5,     6,     5,    22,   371,    37,   368,   369,
      17,   371,    34,    37,    36,    37,    34,     5,   302,   303,
     304,   305,   306,   307,   308,   309,    34,   477,    36,     5,
       6,    34,   482,    36,    37,     6,    37,   324,    34,    35,
     324,   325,   326,   327,   328,   329,   330,   331,   335,    37,
     334,   335,     5,   337,    16,     5,     5,   366,    34,     5,
      36,    37,     6,     5,     6,    17,   350,   351,    34,    35,
     354,   355,    34,    35,   349,   359,    34,   361,    36,    34,
     364,    36,   172,   173,    37,   362,   363,    37,    37,   539,
      38,    37,    34,   453,    36,    37,     5,     6,    79,   383,
       5,     6,     5,    34,   391,    36,    34,   391,    36,   393,
      34,   395,    36,   397,    34,   399,    36,   401,     5,   403,
     407,   405,    34,   407,    36,    34,   410,    36,    37,    34,
      17,    36,    37,     6,   409,    22,    35,    82,    35,    58,
     449,    12,    35,     5,     6,     6,   430,     6,   425,    38,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,     5,
       6,    42,    34,    56,    36,    37,     5,     6,     4,   466,
      58,     5,   466,   467,   468,   469,   470,    38,   472,    60,
      61,    62,    63,    64,    65,    66,    67,     6,    34,   483,
      36,    37,    58,    79,   488,    34,    34,    36,    37,   486,
     487,     5,   499,     5,   523,   499,     5,   501,    34,   503,
      38,   505,     3,   507,    82,    83,   510,    35,    38,    35,
     537,     6,   541,   542,   509,    16,     6,   512,   515,    20,
      21,   550,     5,    38,    58,    36,    27,    28,    29,    17,
      80,    58,   561,    34,    35,    34,    38,    37,    39,    40,
      41,    42,    43,    36,    45,    17,    47,    48,   552,    50,
      51,    52,    53,    54,    55,    79,    38,    58,    59,    60,
      61,    62,    63,    64,    65,    66,    67,    68,    69,     3,
      22,    23,    24,    25,    26,    36,    77,    17,    79,    80,
      81,    37,    16,    37,    28,    29,    20,    21,    32,    37,
      34,    35,    36,    27,    28,    29,   430,   239,   483,   187,
      34,    35,   228,     2,    53,    39,    40,    41,    42,    43,
     365,    45,    -1,    47,    48,    -1,    50,    51,    52,    53,
      54,    55,    -1,    -1,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    77,    -1,    79,    80,    81,    -1,    16,
      -1,    -1,    -1,    20,    21,    -1,    -1,    -1,    -1,    -1,
      27,    28,    29,    -1,    -1,    -1,    -1,    34,    35,    -1,
      -1,    -1,    39,    40,    41,    42,    43,    -1,    45,    -1,
      47,    48,    -1,    50,    51,    52,    53,    54,    55,    -1,
      -1,    58,    59,    60,    61,    62,    63,    64,    65,    66,
      67,    68,    69,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      77,    -1,    79,    80,    81,    -1,    16,    -1,    -1,    -1,
      20,    21,    -1,    -1,    -1,    -1,    -1,    27,    28,    29,
      -1,    -1,    -1,    -1,    34,    35,    -1,    -1,    -1,    39,
      40,    41,    42,    43,    -1,    45,    -1,    47,    48,    -1,
      50,    51,    52,    53,    54,    55,    -1,    -1,    58,    59,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    69,
      20,    21,    22,    23,    24,    25,    26,    77,    -1,    79,
      80,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    35,    -1,
      -1,    28,    29,    -1,    -1,    42,    -1,    34,    35,    36,
      35,    38,    -1,    -1,    -1,    82,    -1,    42,     5,     6,
      -1,    -1,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    -1,    -1,    -1,    82,    60,    61,    62,    63,    64,
      65,    66,    67,    -1,     5,     6,    -1,    34,    -1,    36,
      37,    -1,    -1,    82,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    34,    -1,    36,    37,    -1,     5,     6,
      -1,    42,     5,     6,    -1,    -1,    -1,    -1,     5,     6,
      -1,    -1,    -1,    -1,    -1,     5,     6,    -1,    -1,    60,
      61,    62,    63,    64,    65,    66,    67,    34,    -1,    36,
      37,    34,    -1,    36,    37,    42,    -1,    34,    79,    36,
      37,    -1,     5,     6,    34,    42,    36,    37,    82,     5,
       6,    -1,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    -1,    -1,    60,    61,    62,    63,    64,    65,    66,
      67,    34,    79,    36,    37,    -1,     5,     6,    34,    42,
      36,    37,    79,    -1,    -1,    -1,     5,     6,    60,    61,
      62,    63,    64,    65,    66,    67,    -1,    60,    61,    62,
      63,    64,    65,    66,    67,    34,    -1,    36,    37,    -1,
      -1,    -1,    -1,    42,    -1,    34,    79,    36,    37,    -1,
       5,     6,    -1,    42,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    -1,
      -1,    60,    61,    62,    63,    64,    65,    66,    67,    34,
      79,    36,    37,    -1,    -1,    -1,    -1,    42,    -1,    -1,
      79,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    12,    -1,
      -1,    -1,    -1,    -1,    -1,    60,    61,    62,    63,    64,
      65,    66,    67,    -1,    16,    -1,    -1,    -1,    20,    21,
      -1,    -1,    -1,    -1,    79,    27,    28,    29,    42,    -1,
      -1,    -1,    34,    35,    -1,    -1,    -1,    39,    40,    41,
      42,    -1,    -1,    45,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    12,    -1,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    68,    -1,    -1,    -1,
      16,    -1,    -1,    -1,    20,    21,    -1,    -1,    -1,    -1,
      82,    27,    28,    29,    42,    -1,    -1,    -1,    34,    35,
      -1,    -1,    38,    39,    40,    41,    42,    -1,    -1,    45,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      -1,    -1,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    16,    -1,    -1,    -1,    20,    21,    -1,    -1,
      -1,    -1,    -1,    27,    28,    29,    82,    -1,    -1,    -1,
      34,    35,    -1,    -1,    -1,    39,    40,    41,    42,    -1,
      -1,    45,    60,    61,    62,    63,    64,    65,    66,    67,
      -1,    -1,    12,    -1,    58,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    -1,    -1,    -1,    16,    -1,
      -1,    -1,    20,    21,    -1,    -1,    -1,    -1,    82,    27,
      28,    29,    42,    -1,    -1,    -1,    34,    35,    -1,    -1,
      12,    39,    40,    41,    42,    -1,    -1,    45,    12,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    -1,    -1,
      58,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      42,    -1,    -1,    -1,    12,    -1,    -1,    -1,    42,    -1,
      -1,    -1,    12,    -1,    82,    -1,    -1,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    60,    61,    62,    63,
      64,    65,    66,    67,    42,    -1,    -1,    -1,    12,    -1,
      -1,    -1,    42,    -1,    -1,    -1,    12,    -1,    -1,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      60,    61,    62,    63,    64,    65,    66,    67,    42,    -1,
      -1,    -1,    12,    -1,    -1,    -1,    42,    -1,    35,    -1,
      -1,    -1,    -1,    -1,    -1,    42,    60,    61,    62,    63,
      64,    65,    66,    67,    60,    61,    62,    63,    64,    65,
      66,    67,    42,    60,    61,    62,    63,    64,    65,    66,
      67,    -1,    -1,    -1,    -1,    -1,    16,    -1,    -1,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    16,    -1,
      -1,    -1,    20,    21,    34,    35,    36,    -1,    -1,    27,
      28,    29,    42,    -1,    -1,    -1,    34,    35,    -1,    -1,
      -1,    39,    40,    41,    42,    -1,    -1,    45,    -1,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    16,    -1,
      58,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      16,    -1,    -1,    -1,    20,    21,    34,    35,    36,    -1,
      -1,    27,    28,    29,    42,    -1,    -1,    -1,    34,    35,
      -1,    -1,    -1,    39,    40,    41,    42,    -1,    -1,    45,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      -1,    -1,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    16,    -1,    -1,    -1,    20,    21,    -1,    -1,
      -1,    -1,    -1,    27,    28,    29,    16,    -1,    -1,    -1,
      34,    35,    -1,    -1,    -1,    39,    40,    41,    42,    -1,
      -1,    45,    -1,    -1,    34,    35,    -1,    -1,    -1,    39,
      40,    41,    42,    -1,    58,    45,    60,    61,    62,    63,
      64,    65,    66,    67,    16,    -1,    -1,    -1,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    16,    -1,
      -1,    -1,    34,    35,    36,    -1,    -1,    -1,    -1,    -1,
      42,    -1,    -1,    -1,    -1,    -1,    34,    35,    36,    -1,
      -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    16,    -1,    -1,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      16,    -1,    -1,    -1,    34,    35,    36,    -1,    -1,    -1,
      -1,    -1,    42,    -1,    -1,    -1,    -1,    -1,    34,    35,
      36,    -1,    -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    16,    -1,
      -1,    -1,    -1,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    16,    -1,    -1,    -1,    34,    35,    36,    -1,
      -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,    -1,    -1,
      34,    35,    36,    -1,    -1,    -1,    -1,    -1,    42,    -1,
      -1,    -1,    60,    61,    62,    63,    64,    65,    66,    67,
      16,    -1,    -1,    -1,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,    16,    -1,    -1,    -1,    -1,    35,
      -1,    -1,    -1,    -1,    -1,    -1,    42,    -1,    -1,    -1,
      -1,    -1,    -1,    35,    -1,    -1,    -1,    -1,    -1,    -1,
      42,    -1,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    42,    -1,    -1,    -1,    58,    -1,    60,    61,
      62,    63,    64,    65,    66,    67,    42,    -1,    58,    -1,
      60,    61,    62,    63,    64,    65,    66,    67,    42,    -1,
      -1,    -1,    58,    -1,    60,    61,    62,    63,    64,    65,
      66,    67,    -1,    -1,    -1,    -1,    60,    61,    62,    63,
      64,    65,    66,    67,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    60,
      61,    62,    63,    64,    65,    66,    67
};

/* YYSTOS[STATE-NUM] -- The (internal number of the) accessing
   symbol of state STATE-NUM.  */
static const yytype_uint8 yystos[] =
{
       0,     3,    16,    20,    21,    27,    28,    29,    34,    35,
      39,    40,    41,    42,    43,    45,    47,    48,    50,    51,
      52,    53,    54,    55,    58,    59,    60,    61,    62,    63,
      64,    65,    66,    67,    68,    69,    77,    79,    80,    85,
      86,    87,    93,    96,    97,   100,   103,   107,   109,   110,
     113,   115,   120,   121,   122,   123,   124,   129,   130,   131,
     132,   133,    34,    60,    61,    62,    63,    64,    65,    66,
      67,   129,    58,    60,    61,    62,    63,    64,    65,    66,
      67,   120,   122,   128,    42,    60,    61,    62,    63,    64,
      65,    66,    67,    90,   101,   102,    45,    45,    79,    79,
     120,    16,    34,    35,    58,    90,    93,    34,    36,    34,
      36,    34,    36,    34,    36,    34,    36,    34,    36,    34,
      36,    34,    36,    90,     0,    46,   115,   104,    16,    35,
      90,    94,    99,    79,    87,    34,    35,    34,    80,     5,
      79,   131,     6,    70,    71,    72,    73,    74,    75,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    82,    83,
       5,    22,    31,    33,    28,    29,    32,    34,    35,    36,
     120,    17,    37,     5,    38,     6,    34,     5,    79,    79,
      58,    82,   124,   125,   126,    58,     6,    34,    90,    42,
      60,    61,    62,    63,    64,    65,    66,    67,    68,    90,
     125,   127,    90,   127,    90,   127,    90,   127,    90,   127,
      90,   127,    90,   127,    90,   127,    90,    34,    35,   118,
     119,    90,    91,    58,    58,    89,    90,     6,    35,     5,
      81,   108,    93,   111,   120,    90,   114,   120,    87,   120,
     122,   122,   122,   122,   122,   122,   122,   124,   124,   124,
     124,   124,   124,   124,   124,   124,   124,   124,   124,   124,
     124,   124,   124,   124,   124,   124,   124,   124,    60,    61,
      62,    63,    64,    65,    66,    67,    60,    61,    62,    63,
      64,    65,    66,    67,   130,   130,   127,    38,   125,    90,
      37,   122,    60,    61,    62,    63,    64,    65,    66,    67,
      90,    92,   123,    92,   101,    17,    82,     5,    37,    37,
       5,    38,   120,    16,    35,    60,    62,    63,    64,    65,
      66,    67,    88,    90,    93,    34,     6,     5,    37,    37,
      37,    37,    37,    37,    37,    37,    90,   128,   115,     6,
      34,     5,    79,    17,    38,     5,    38,   123,   123,    35,
      94,   112,    79,    79,     5,    82,    37,    81,    82,    82,
      37,     5,    38,   115,    90,    90,    90,    90,    90,    90,
      90,    90,     6,     5,    37,    35,   124,   127,    58,    35,
      79,    35,    88,    12,    90,    12,    90,    12,    90,    12,
      90,    12,    90,    12,    90,    12,    90,     5,    37,     6,
      12,    90,    88,   123,    60,    61,    62,    63,    64,    65,
      66,    67,    68,    90,   125,     6,    38,   122,    92,    91,
      35,    90,    95,    98,    90,     6,    35,    38,    91,   120,
     120,    90,   133,   115,    56,   117,   124,   124,   125,     4,
     123,    92,    58,    82,    38,    58,    88,    38,    90,    90,
      90,    90,    90,    90,    90,    16,    35,    60,    62,    64,
      66,    90,    93,   106,   122,    90,    37,     6,   120,    79,
      37,    89,    34,     5,   123,   123,    79,    79,     5,    38,
      34,    38,   115,     5,    38,   124,    35,    38,    38,    35,
      88,    12,    90,    12,    90,    12,    90,    12,    90,     6,
      12,    90,     6,   105,   123,     5,    38,   123,    95,    38,
     120,   120,    90,   116,    36,    58,    58,    17,    88,    38,
      90,    90,    90,    90,   122,    90,   122,    80,   120,    34,
      37,    37,    37,   115,    36,    38,    38,    38,    17,    79,
      87,    37,    79,   123,   115,   115,    36,    17,    81,    90,
      37,    37,    37,   115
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
#line 381 "lg.ypp"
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
#line 489 "lg.ypp"
    {ff_dbg_lookahead=(yychar!=YYEMPTY);(yyval.cinst) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 5:
#line 490 "lg.ypp"
    {ff_dbg_lookahead=(yychar!=YYEMPTY);(yyval.cinst) = ((yyvsp[(1) - (2)].cinst)+=(yyvsp[(2) - (2)].cexp));;}
    break;

  case 6:
#line 496 "lg.ypp"
    { (yyval.clist_id) = new ListOfId();;}
    break;

  case 7:
#line 497 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (1)].str)));;}
    break;

  case 8:
#line 498 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (3)].str),(yyvsp[(3) - (3)].cexp)));;}
    break;

  case 9:
#line 499 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,2> **>()));;}
    break;

  case 10:
#line 500 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,2> **>(),true));;}
    break;

  case 11:
#line 501 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,3> **>()));;}
    break;

  case 12:
#line 502 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,3> **>(),true));;}
    break;

  case 13:
#line 503 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,30> **>()));;}
    break;

  case 14:
#line 504 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,30> **>(),true));;}
    break;

  case 15:
#line 505 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,4> **>()));;}
    break;

  case 16:
#line 506 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,4> **>(),true));;}
    break;

  case 17:
#line 507 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,40> **>())); ;}
    break;

  case 18:
#line 508 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,40> **>(),true)); ;}
    break;

  case 19:
#line 509 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,5> **>()));;}
    break;

  case 20:
#line 510 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,5> **>(),true));;}
    break;

  case 21:
#line 511 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),Find((yyvsp[(1) - (2)].str)),atype<FE<double,50> **>()));;}
    break;

  case 22:
#line 512 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),Find((yyvsp[(1) - (3)].str)),atype<FE<double,50> **>(),true));;}
    break;

  case 23:
#line 513 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (2)].str),C_F0(),(yyvsp[(1) - (2)].type)->right()));;}
    break;

  case 24:
#line 514 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str),C_F0(),(yyvsp[(1) - (3)].type),true));;}
    break;

  case 25:
#line 515 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(2) - (3)].clist_id)));;}
    break;

  case 26:
#line 516 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (5)].clist_id),true,true));;}
    break;

  case 27:
#line 517 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (4)].clist_id),true,false));;}
    break;

  case 28:
#line 518 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (3)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str)));;}
    break;

  case 29:
#line 519 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (5)].clist_id)));;}
    break;

  case 30:
#line 520 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (6)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (6)].clist_id),false,true));;}
    break;

  case 31:
#line 521 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (7)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (7)].clist_id),true,true));;}
    break;

  case 32:
#line 522 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (6)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (6)].clist_id),true,false));;}
    break;

  case 33:
#line 523 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (5)].str),(yyvsp[(5) - (5)].cexp)));;}
    break;

  case 34:
#line 524 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,2> **>()));;}
    break;

  case 35:
#line 525 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,2> **>(),true));;}
    break;

  case 36:
#line 526 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,3> **>()));;}
    break;

  case 37:
#line 527 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,3> **>(),true));;}
    break;

  case 38:
#line 528 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,4> **>()));;}
    break;

  case 39:
#line 529 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,4> **>(),true));;}
    break;

  case 40:
#line 530 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),Find((yyvsp[(3) - (4)].str)),atype<FE<double,5> **>()));;}
    break;

  case 41:
#line 531 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),Find((yyvsp[(3) - (5)].str)),atype<FE<double,5> **>(),true));;}
    break;

  case 42:
#line 532 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (4)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(4) - (4)].str),C_F0(),(yyvsp[(3) - (4)].type)->right()));;}
    break;

  case 43:
#line 533 "lg.ypp"
    { (yyval.clist_id) = (yyvsp[(1) - (5)].clist_id); (yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str),C_F0(),(yyvsp[(3) - (5)].type),true));;}
    break;

  case 44:
#line 536 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (1)].str)));;}
    break;

  case 45:
#line 537 "lg.ypp"
    { (yyval.clist_id)=(yyvsp[(1) - (3)].clist_id)  ; (yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str)));;}
    break;

  case 55:
#line 545 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariable>((yyvsp[(1) - (1)].str),dcltype);;}
    break;

  case 56:
#line 546 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariable>((yyvsp[(1) - (3)].str),dcltype,(yyvsp[(3) - (3)].cexp));;}
    break;

  case 57:
#line 547 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariable>((yyvsp[(1) - (4)].str),dcltype,(yyvsp[(3) - (4)].args));(yyvsp[(3) - (4)].args).destroy();;}
    break;

  case 58:
#line 548 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 59:
#line 554 "lg.ypp"
    { (yyval.args)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 60:
#line 555 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 61:
#line 556 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 62:
#line 557 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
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
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 66:
#line 561 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 67:
#line 562 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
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
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 71:
#line 566 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 72:
#line 567 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (2)].str));;}
    break;

  case 73:
#line 568 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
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
    { (yyval.args)=make_pair<const char *,const C_F0>((const char *) (yyvsp[(1) - (3)].str),(C_F0) (yyvsp[(3) - (3)].cexp));;}
    break;

  case 77:
#line 572 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += (yyvsp[(3) - (3)].args)); (yyvsp[(3) - (3)].args).destroy(); ;}
    break;

  case 79:
#line 578 "lg.ypp"
    {(yyval.type)=TypeArray((yyvsp[(1) - (4)].type),(yyvsp[(3) - (4)].type));;}
    break;

  case 80:
#line 579 "lg.ypp"
    {(yyval.type)=TypeArray(TypeArray((yyvsp[(1) - (7)].type),(yyvsp[(3) - (7)].type)),(yyvsp[(6) - (7)].type));;}
    break;

  case 81:
#line 580 "lg.ypp"
    {(yyval.type)=TypeArray((yyvsp[(1) - (6)].type),(yyvsp[(3) - (6)].type),(yyvsp[(5) - (6)].type));;}
    break;

  case 82:
#line 581 "lg.ypp"
    {(yyval.type)=TypeArray(TypeArray((yyvsp[(1) - (9)].type),(yyvsp[(3) - (9)].type),(yyvsp[(5) - (9)].type)),(yyvsp[(8) - (9)].type));;}
    break;

  case 83:
#line 582 "lg.ypp"
    {(yyval.type)=TypeTemplate((yyvsp[(1) - (4)].type),(yyvsp[(3) - (4)].type));;}
    break;

  case 84:
#line 583 "lg.ypp"
    {(yyval.type)=TypeArray(TypeTemplate((yyvsp[(1) - (7)].type),(yyvsp[(3) - (7)].type)),(yyvsp[(6) - (7)].type));;}
    break;

  case 85:
#line 584 "lg.ypp"
    {(yyval.type)=TypeArray(TypeTemplate((yyvsp[(1) - (9)].type),(yyvsp[(3) - (9)].type)),(yyvsp[(6) - (9)].type),(yyvsp[(8) - (9)].type));;}
    break;

  case 86:
#line 588 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(1) - (1)].str),currentblock,fespacetype,fespacecomplex,fespacedim); ;}
    break;

  case 87:
#line 589 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(1) - (4)].str),currentblock,fespacetype,(yyvsp[(3) - (4)].cexp),fespacecomplex,fespacedim); ;}
    break;

  case 88:
#line 590 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(1) - (3)].str),currentblock,fespacetype,(yyvsp[(3) - (3)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 89:
#line 591 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(2) - (3)].clist_id),currentblock,fespacetype,fespacecomplex,fespacedim);;}
    break;

  case 90:
#line 592 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(2) - (6)].clist_id),currentblock,fespacetype,(yyvsp[(5) - (6)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 91:
#line 593 "lg.ypp"
    { (yyval.cexp) =  NewFEvariable((yyvsp[(2) - (5)].clist_id),currentblock,fespacetype,(yyvsp[(5) - (5)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 92:
#line 597 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(1) - (4)].str),currentblock,fespacetype,(yyvsp[(3) - (4)].cexp),fespacecomplex,fespacedim); ;}
    break;

  case 93:
#line 598 "lg.ypp"
    { (yyval.cexp) =  NewFEarray((yyvsp[(2) - (6)].clist_id),currentblock,fespacetype,(yyvsp[(5) - (6)].cexp),fespacecomplex,fespacedim);;}
    break;

  case 94:
#line 603 "lg.ypp"
    { fespacedim=2;;}
    break;

  case 95:
#line 604 "lg.ypp"
    { fespacedim=1;;}
    break;

  case 96:
#line 605 "lg.ypp"
    { fespacedim=3;;}
    break;

  case 97:
#line 606 "lg.ypp"
    { fespacedim=4;;}
    break;

  case 98:
#line 607 "lg.ypp"
    { fespacedim=5;;}
    break;

  case 99:
#line 608 "lg.ypp"
    { fespacedim=6;;}
    break;

  case 100:
#line 609 "lg.ypp"
    { fespacedim=7;;}
    break;

  case 101:
#line 610 "lg.ypp"
    { fespacedim = 40;;}
    break;

  case 102:
#line 611 "lg.ypp"
    { fespacedim = 30;;}
    break;

  case 103:
#line 612 "lg.ypp"
    { fespacedim = 50;;}
    break;

  case 104:
#line 615 "lg.ypp"
    {fespacecomplex=false;  fespacetype = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 105:
#line 616 "lg.ypp"
    {
             if ((yyvsp[(3) - (4)].type) != typevarreal && (yyvsp[(3) - (4)].type) != typevarcomplex) lgerror (" type of finite element <real> or <complex>");
             fespacecomplex=((yyvsp[(3) - (4)].type)==typevarcomplex);
             fespacetype = Find((yyvsp[(1) - (4)].str));;}
    break;

  case 106:
#line 621 "lg.ypp"
    {  (yyval.cexp) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 107:
#line 622 "lg.ypp"
    { (yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 108:
#line 624 "lg.ypp"
    {  (yyval.cexp) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 109:
#line 625 "lg.ypp"
    { (yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 110:
#line 627 "lg.ypp"
    { (yyval.cexp)=0;  (yyval.cexp) = (yyvsp[(2) - (2)].cexp);;}
    break;

  case 111:
#line 628 "lg.ypp"
    { (yyval.cexp)=0;  (yyval.cexp) = (yyvsp[(5) - (5)].cexp);;}
    break;

  case 112:
#line 631 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariableFES,KN<size_t>>((yyvsp[(1) - (4)].str),typeFESpace((yyvsp[(3) - (4)].args)),(yyvsp[(3) - (4)].args),dimFESpaceImage((yyvsp[(3) - (4)].args)));
     (yyvsp[(3) - (4)].args).destroy(); ;}
    break;

  case 113:
#line 634 "lg.ypp"
    {(yyval.cexp)=currentblock->NewVar<LocalVariableFES,KN<size_t>>((yyvsp[(1) - (3)].str),typeFESpace((yyvsp[(3) - (3)].args)),(yyvsp[(3) - (3)].args),dimFESpaceImage((yyvsp[(3) - (3)].args)));
     (yyvsp[(3) - (3)].args).destroy(); ;}
    break;

  case 115:
#line 639 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 116:
#line 642 "lg.ypp"
    {dcltype=(yyvsp[(1) - (1)].type);;}
    break;

  case 117:
#line 642 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(3) - (4)].cexp);;}
    break;

  case 118:
#line 643 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(2) - (3)].cexp);;}
    break;

  case 119:
#line 644 "lg.ypp"
    { (yyval.cexp)=(yyvsp[(1) - (2)].cexp);;}
    break;

  case 120:
#line 645 "lg.ypp"
    {(yyval.cexp)=currentblock->NewID((yyvsp[(1) - (5)].type),(yyvsp[(2) - (5)].str),(yyvsp[(4) - (5)].cexp));;}
    break;

  case 121:
#line 647 "lg.ypp"
    {   /* use the stack to store the prev return type*/
                      assert(kkembtype+1<nbembtype);
                      rettype[++kkembtype] = (yyvsp[(2) - (6)].type)->right();
                      routineinblock[kkembtype] = currentblock;
                      (yyvsp[(5) - (6)].routine)=new Routine((yyvsp[(1) - (6)].type),(yyvsp[(2) - (6)].type)->right(),(yyvsp[(3) - (6)].str),(yyvsp[(5) - (6)].clist_id),currentblock);
		      // routineinblock[kkembtype]->Add($3,"(",$<routine>5); //pas recursif pour l'instanat test  FH 27 dec 2008
                     // cout << " \n after new routine \n " << endl;
                      ;}
    break;

  case 122:
#line 656 "lg.ypp"
    { currentblock=(yyvsp[(5) - (10)].routine)->Set((yyvsp[(9) - (10)].cinst));
                       currentblock->Add((yyvsp[(3) - (10)].str),"(",(yyvsp[(5) - (10)].routine)); //pas recursif pour l'instant test  FH 27 dec 2008
                       kkembtype--;
                       (yyval.cexp)=0;

                        ;}
    break;

  case 123:
#line 663 "lg.ypp"
    {Block::open(currentblock); (yyvsp[(1) - (5)].type)->SetArgs((yyvsp[(4) - (5)].clist_id));;}
    break;

  case 124:
#line 665 "lg.ypp"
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

  case 125:
#line 678 "lg.ypp"
    {  Block::open(currentblock);;}
    break;

  case 126:
#line 679 "lg.ypp"
    { (yyval.endb)=Block::snewclose(currentblock);
//  $$=currentblock->close(currentblock);
;}
    break;

  case 127:
#line 683 "lg.ypp"
    {ffassert(inloopcount<sizeStackOfLoop);  // modif FH july 2005
                StackOfLoop[inloopcount++]=currentblock;;}
    break;

  case 128:
#line 685 "lg.ypp"
    {ffassert(inloopcount<sizeStackOfLoop);
                StackOfLoop[inloopcount++]=currentblock;;}
    break;

  case 129:
#line 689 "lg.ypp"
    {dcltype=(yyvsp[(1) - (1)].type); Block::open(currentblock);  ;}
    break;

  case 130:
#line 690 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(3) - (3)].cexp);;}
    break;

  case 131:
#line 692 "lg.ypp"
    { Block::open(currentblock);;}
    break;

  case 132:
#line 694 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (1)].str)));Block::open(currentblock); ;}
    break;

  case 133:
#line 695 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (3)].str)));(yyval.clist_id)->push_back(UnId((yyvsp[(3) - (3)].str)));Block::open(currentblock); ;}
    break;

  case 134:
#line 696 "lg.ypp"
    { (yyval.clist_id) = new ListOfId(); (yyval.clist_id)->push_back(UnId((yyvsp[(1) - (5)].str)));(yyval.clist_id)->push_back(UnId((yyvsp[(3) - (5)].str)));(yyval.clist_id)->push_back(UnId((yyvsp[(5) - (5)].str)));Block::open(currentblock); ;}
    break;

  case 135:
#line 698 "lg.ypp"
    {(yyval.cexp)=0;;}
    break;

  case 136:
#line 699 "lg.ypp"
    {zzzfff->input((yyvsp[(2) - (2)].str));(yyval.cexp)= 0; ;}
    break;

  case 137:
#line 700 "lg.ypp"
    {load((yyvsp[(2) - (2)].str));(yyval.cexp)= 0; ;}
    break;

  case 138:
#line 701 "lg.ypp"
    {(yyval.cexp)=currentblock->close(currentblock,Try((yyvsp[(3) - (5)].cinst),(yyvsp[(5) - (5)].cexp)));;}
    break;

  case 139:
#line 702 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(1) - (2)].cexp);;}
    break;

  case 140:
#line 703 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 141:
#line 705 "lg.ypp"
    {(yyvsp[(5) - (6)].cexp)=ForAll(currentblock,(yyvsp[(3) - (6)].clist_id),(yyvsp[(5) - (6)].cexp)); delete (yyvsp[(3) - (6)].clist_id); ;}
    break;

  case 142:
#line 706 "lg.ypp"
    {
                    inloopcount--;
                    (yyval.cexp)=Block::close(currentblock,C_F0(ForAll((yyvsp[(5) - (8)].cexp),(yyvsp[(8) - (8)].cexp))));
                 ;}
    break;

  case 143:
#line 710 "lg.ypp"
    {inloopcount--; (yyval.cexp)=For((yyvsp[(3) - (9)].cexp),(yyvsp[(5) - (9)].cexp),(yyvsp[(7) - (9)].cexp),(yyvsp[(9) - (9)].cexp));;}
    break;

  case 144:
#line 712 "lg.ypp"
    {inloopcount--;
                 (yyval.cexp)=Block::close(currentblock,C_F0(For((yyvsp[(3) - (9)].cexp),(yyvsp[(5) - (9)].cexp),(yyvsp[(7) - (9)].cexp),(yyvsp[(9) - (9)].cexp))));
                ;}
    break;

  case 145:
#line 715 "lg.ypp"
    {inloopcount--;(yyval.cexp)=While((yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 146:
#line 716 "lg.ypp"
    {(yyval.cexp)=FIf((yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 147:
#line 717 "lg.ypp"
    {(yyval.cexp)=FIf((yyvsp[(3) - (7)].cexp),(yyvsp[(5) - (7)].cexp),(yyvsp[(7) - (7)].cexp));;}
    break;

  case 148:
#line 718 "lg.ypp"
    { /* [[begin:]] [[end:]] */
             (yyvsp[(2) - (3)].cinst).setclose((yyvsp[(3) - (3)].endb));
             (yyval.cexp)=(yyvsp[(2) - (3)].cinst);
                    //  $$=C_F0(new E_block($2,$3),atype<void>());
         ;}
    break;

  case 149:
#line 723 "lg.ypp"
    { /* <<BORDER_ID>> */
                      (yyval.cexp)=0;currentblock->NewID(atype<const E_Border *>(),(yyvsp[(2) - (3)].str),C_F0(TheOperators,"[border]",(yyvsp[(3) - (3)].args)));;}
    break;

  case 150:
#line 725 "lg.ypp"
    {
                      (yyval.cexp)=0;currentblock->NewID(atype<const E_Border *>(),(yyvsp[(2) - (6)].str),C_F0(TheOperators,"[border]",(yyvsp[(4) - (6)].args)));;}
    break;

  case 151:
#line 728 "lg.ypp"
    {
                    if(inloopcount)
                      (yyval.cexp)= C_F0(new E_throw(E_exception::e_break),atype<void>());
                    else lgerror("break not in loop");;}
    break;

  case 152:
#line 732 "lg.ypp"
    {
                    if(inloopcount)
                        (yyval.cexp)= C_F0(new E_throw(E_exception::e_continue),atype<void>()) ;
                    else lgerror("continue not in loop");;}
    break;

  case 153:
#line 736 "lg.ypp"
    {
                    if (kkembtype>=0)
                      (yyval.cexp)= C_F0(new E_throw(E_exception::e_return,(rettype[kkembtype]->CastTo((yyvsp[(2) - (3)].cexp))).OnReturn()) ,atype<void>());
                     else lgerror(" return not in routine ");;}
    break;

  case 154:
#line 743 "lg.ypp"
    {(yyval.cexp) =  (yyvsp[(7) - (7)].cexp); ;}
    break;

  case 155:
#line 746 "lg.ypp"
    {
   Block::open(currentblock);
   (yyval.args) = currentblock->NewVar<LocalVariable>((yyvsp[(2) - (7)].str),atype<double*>());
   (yyval.args)+= (yyvsp[(4) - (7)].cexp);
   (yyval.args)+= (yyvsp[(6) - (7)].cexp);
   (yyval.args)+= currentblock->NewVar<LocalVariable>("IndexBorder",atype<long*>());;}
    break;

  case 156:
#line 754 "lg.ypp"
    {
    Block::open(currentblock);
    (yyval.args) = currentblock->NewVar<LocalVariable>((yyvsp[(2) - (9)].str),atype<double*>());
    (yyval.args)+= (yyvsp[(4) - (9)].cexp);
    (yyval.args)+= (yyvsp[(6) - (9)].cexp);
    (yyval.args)+= currentblock->NewVar<LocalVariable>((yyvsp[(8) - (9)].str),atype<long*>());;}
    break;

  case 157:
#line 762 "lg.ypp"
    {
    //currentblock->close(currentblock;);
   (yyval.args) = ((yyvsp[(1) - (2)].args) += currentblock->close(currentblock,(yyvsp[(2) - (2)].cexp)));
   ;}
    break;

  case 159:
#line 770 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 166:
#line 783 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 167:
#line 784 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"+=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 168:
#line 785 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"-=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 169:
#line 786 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"*=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 170:
#line 787 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"/=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 171:
#line 788 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,".*=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 172:
#line 789 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"./=",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 174:
#line 795 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"?:",(yyvsp[(1) - (5)].cexp),(yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 175:
#line 796 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"::",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 176:
#line 797 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,"::",(yyvsp[(1) - (5)].cexp),(yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 178:
#line 802 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 179:
#line 803 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 180:
#line 804 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 181:
#line 805 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 182:
#line 806 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 183:
#line 807 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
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
#line 824 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 198:
#line 825 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,":");;}
    break;

  case 199:
#line 826 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,":",(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 200:
#line 827 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,":",(yyvsp[(1) - (5)].cexp),(yyvsp[(3) - (5)].cexp),(yyvsp[(5) - (5)].cexp));;}
    break;

  case 201:
#line 832 "lg.ypp"
    {
      (yyval.args) = (yyvsp[(1) - (3)].cexp);
      (yyval.args) += (yyvsp[(3) - (3)].args); ;}
    break;

  case 202:
#line 836 "lg.ypp"
    {(yyval.args) = 0;;}
    break;

  case 203:
#line 837 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 204:
#line 838 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 205:
#line 839 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 206:
#line 840 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 207:
#line 841 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
    break;

  case 208:
#line 842 "lg.ypp"
    {(yyval.args) = Find((yyvsp[(1) - (1)].str));;}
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
    {(yyval.args) = make_pair<const char *,const C_F0>((const char *) (yyvsp[(1) - (3)].str),(C_F0) (yyvsp[(3) - (3)].cexp));;}
    break;

  case 213:
#line 847 "lg.ypp"
    {(yyval.args) = (yyvsp[(1) - (1)].cexp);;}
    break;

  case 214:
#line 848 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 215:
#line 849 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 216:
#line 850 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 217:
#line 851 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 218:
#line 852 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 219:
#line 853 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 220:
#line 854 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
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
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += (yyvsp[(3) - (3)].cexp));;}
    break;

  case 224:
#line 860 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (5)].args)+= make_pair<const char *,const C_F0>((const char *)(yyvsp[(3) - (5)].str),(C_F0) (yyvsp[(5) - (5)].cexp)));;}
    break;

  case 225:
#line 863 "lg.ypp"
    {(yyval.args)=(yyvsp[(1) - (1)].cexp);;}
    break;

  case 226:
#line 864 "lg.ypp"
    {(yyval.args) = ((yyvsp[(1) - (3)].args) += (yyvsp[(3) - (3)].cexp));;}
    break;

  case 227:
#line 867 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 228:
#line 868 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 229:
#line 869 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 230:
#line 870 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 231:
#line 871 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 232:
#line 872 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 233:
#line 873 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 234:
#line 874 "lg.ypp"
    { (yyval.args)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 235:
#line 875 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 236:
#line 876 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 237:
#line 877 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 238:
#line 878 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 239:
#line 879 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 240:
#line 880 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 241:
#line 881 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 242:
#line 882 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
    break;

  case 243:
#line 883 "lg.ypp"
    { (yyval.args) = ((yyvsp[(1) - (3)].args) += Find((yyvsp[(3) - (3)].str)));;}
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

  case 252:
#line 895 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(1) - (2)].oper),(yyvsp[(2) - (2)].cexp));;}
    break;

  case 254:
#line 900 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 255:
#line 901 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (3)].oper),(yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].cexp));;}
    break;

  case 257:
#line 906 "lg.ypp"
    {(yyval.cexp)=C_F0(TheOperators,(yyvsp[(2) - (2)].oper),(yyvsp[(1) - (2)].cexp));;}
    break;

  case 258:
#line 914 "lg.ypp"
    {(yyval.cexp)=Find((yyvsp[(1) - (1)].str));;}
    break;

  case 259:
#line 918 "lg.ypp"
    {(yyval.cexp)= CConstant((yyvsp[(1) - (1)].lnum));;}
    break;

  case 260:
#line 919 "lg.ypp"
    {(yyval.cexp)= CConstant((yyvsp[(1) - (1)].dnum));;}
    break;

  case 261:
#line 920 "lg.ypp"
    {(yyval.cexp)= CConstant(complex<double>(0,(yyvsp[(1) - (1)].dnum)));;}
    break;

  case 262:
#line 921 "lg.ypp"
    {(yyval.cexp)= CConstant<const char *>((yyvsp[(1) - (1)].str));;}
    break;

  case 263:
#line 926 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (4)].cexp),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args));;}
    break;

  case 264:
#line 928 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (4)].cexp),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].cexp));;}
    break;

  case 265:
#line 929 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (6)].cexp),(yyvsp[(2) - (6)].oper),(yyvsp[(3) - (6)].cexp),(yyvsp[(5) - (6)].cexp));;}
    break;

  case 266:
#line 930 "lg.ypp"
    {(yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),"[]");;}
    break;

  case 267:
#line 931 "lg.ypp"
    { (yyval.cexp)=C_F0((yyvsp[(1) - (3)].cexp),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 268:
#line 932 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 269:
#line 933 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 270:
#line 934 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 271:
#line 935 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 272:
#line 936 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 273:
#line 937 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 274:
#line 938 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 275:
#line 939 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 276:
#line 940 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 277:
#line 941 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 278:
#line 942 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 279:
#line 943 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 280:
#line 944 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 281:
#line 945 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 282:
#line 946 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (3)].str)),(yyvsp[(3) - (3)].str)) ;;}
    break;

  case 283:
#line 947 "lg.ypp"
    { (yyval.cexp)=C_F0(Find((yyvsp[(1) - (4)].str)),(yyvsp[(2) - (4)].oper),(yyvsp[(3) - (4)].args)) ;;}
    break;

  case 284:
#line 948 "lg.ypp"
    {(yyval.cexp)=C_F0(TheRightOperators,(yyvsp[(2) - (2)].oper),(yyvsp[(1) - (2)].cexp));;}
    break;

  case 285:
#line 949 "lg.ypp"
    {(yyval.cexp)=C_F0(TheRightOperators,(yyvsp[(2) - (2)].oper),(yyvsp[(1) - (2)].cexp));;}
    break;

  case 286:
#line 950 "lg.ypp"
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

  case 287:
#line 959 "lg.ypp"
    {
           { (yyval.cexp)=(yyvsp[(1) - (4)].type)->right()->Find("<--",basicAC_F0_wa((yyvsp[(3) - (4)].args)));
           if (!(yyval.cexp).left()) { cerr << " no wait to change (args) in " <<
                                      (yyvsp[(1) - (4)].type)->right()->name() << endl;
                              CompileError(" Error in type(exp) "); }
           }
          ;}
    break;

  case 288:
#line 967 "lg.ypp"
    {(yyval.cexp)=(yyvsp[(2) - (3)].cexp);;}
    break;

  case 289:
#line 968 "lg.ypp"
    { (yyval.cexp)=C_F0(TheOperators,"[]",(yyvsp[(2) - (3)].args));;}
    break;

  case 290:
#line 969 "lg.ypp"
    { (yyval.cexp)=C_F0(TheOperators,"<>",(yyvsp[(2) - (3)].args));;}
    break;

  case 291:
#line 970 "lg.ypp"
    { (yyval.cexp)=C_F0(TheOperators,"<>",(yyvsp[(1) - (1)].args));;}
    break;


/* Line 1267 of yacc.c.  */
#line 3979 "lg.tab.cpp"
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


#line 974 "lg.ypp"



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

