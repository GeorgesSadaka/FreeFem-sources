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
#ifndef ERROR_H
#define ERROR_H
#include <cassert>
#include <string>
#include "throwassert.hpp"
#include <exception>

extern int TheCurrentLine;

// Set by the SIGINT (Ctrl-C) handler installed in mainff() (see lg.ypp /
// lg.tab.cpp, next to signalCPUHandler); polled once per statement by
// ListOfInst::operator() (AFunction2.cpp) which, when it sees this set,
// clears it and opens the same debug console as pause() (RunPauseConsole,
// declared in AFunction.hpp) at the current line -- "halt like a pause()".
extern volatile int ff_ctrlCRequested;
// SIGUSR2 (sent by ffglut for a Ctrl-R in its window): the debug console resumes the script, as the command resume
// (set by ffResumeHandler of AFunction.cpp, installed at the first statement; ignored out of the console)
extern volatile int ff_resumeRequested;
void ffResumeHandler(int);
// SIGURG (Ctrl-K in the window of ffglut): the debug console ends FreeFEM, as the command kill (ffKillHandler)
extern volatile int ff_killRequested;
void ffKillHandler(int);
// The ffglut started by this process (a descendant named ffglut*; 0: none, or not the process 0 in parallel), found
// at the first statement (ffFindFfglutPid): a Ctrl-C (ffCtrlCHandler, the handler of SIGINT and SIGUSR1) also sends
// it SIGUSR1, which ends a wait=1 of ffglut (as the key Enter), so the debug console opens at once instead of after
// the key; kill (and Ctrl-K) ends it, so its window is closed with FreeFEM
extern volatile int ff_ffglutPid;
int ffFindFfglutPid();
void ffCtrlCHandler(int);
extern void (*ff_ctrlCHandler0)(int);
// The SIGINT handler of FreeFEM (signalInterruptHandler of lg.ypp, set at the start, read at the first statement), installed again after each
// statement by ListOfInst::operator(): libraries called by the plugins install their own one and keep it (mmg3d,
// mmgs, parmmg, mshmet: signal(SIGINT, MMG5_excfun), which ends the program with "Unexpected error: Abnormal end"),
// so without this, after the first remeshing a Ctrl-C ended FreeFEM instead of opening the debug console.
extern void (*ff_sigintHandler)(int);
// During a call to a library which installs its own SIGINT handler (mmg, ParMmg, mshmet, yams): a Ctrl-C would end
// the program. FFSigintGuard blocks SIGINT for its scope, then puts back the handler of FreeFEM and unblocks it: a
// Ctrl-C during the call is delivered to FreeFEM at the end (the debug console opens at the next statement).
#ifndef _WIN32
#include <csignal>
#include <signal.h>
struct FFSigintGuard {
  struct sigaction old;
  sigset_t oldmask;
  FFSigintGuard() {
    sigaction(SIGINT, 0, &old);
    sigset_t s; sigemptyset(&s); sigaddset(&s, SIGINT);
    pthread_sigmask(SIG_BLOCK, &s, &oldmask);
  }
  ~FFSigintGuard() {
    sigaction(SIGINT, &old, 0);
    pthread_sigmask(SIG_SETMASK, &oldmask, 0);
  }
};
#else
struct FFSigintGuard { };// Windows: the libraries are called as they are
#endif

#if defined(__GNUC__) && __GNUC__+0 < 3
#include <strstream.h>
 typedef  istrstream istringstream   ;
 typedef  ostrstream ostringstream   ;
#define ENDS << '\0'
#define OLDCPP 1 
#else
// car ostringstream n'est pas encore defin sous g++
//  
#include <sstream>
#define ENDS 

#endif

  using std::exception;

extern long mpirank;

class Error : public exception
{ public:
  enum CODE_ERROR { NONE, COMPILE_ERROR,LOAD_ERROR,EXEC_ERROR, MEM_ERROR,MESH_ERROR,ASSERT_ERROR,INTERNAL_ERROR, UNKNOWN };
  
  
private: 
  std::string  message;
  const CODE_ERROR code;
protected:
  Error(CODE_ERROR c,const char * t1,const char * t2,const char * t3=nullptr,
	int n=0,const char * t4=nullptr,const char * t5=nullptr,const char * t6=nullptr,
	const char * t7=nullptr,const char * t8=nullptr,const char * t9=nullptr)     
    : message(),code(c)
  {
    using namespace std;
      ostringstream mess;
    if(t1)  mess << t1;
    if(t2)  mess << t2;
    if(t3)  mess << t3 << n ;
    if(t4)  mess << t4;
    if(t5)  mess << t5;
    if(t6)  mess << t6;
    if(t7)  mess << t7;
    if(t8)  mess << t8;
    if(t9)  mess << t9;
    message = mess.str();
    extern void ShowDebugStack();
    ShowDebugStack();
    if (c!=NONE && mpirank==0) cerr  << message << endl; // cerr << " at exec line  " << TheCurrentLine << endl; 
    }
public:
  virtual int errcode() const {return code;} 
  virtual const char *  what() const   throw () { return message.c_str(); } 
  virtual  ~Error() throw () {}      
};

class ErrorCompile : public Error
{
 public:
  ErrorCompile(const char * Text,int l,const char * t2="") : 
    Error(COMPILE_ERROR,"Compile error : ",Text,"\n\tline number :",l,", ", t2) {}
};
class ErrorLoad : public Error
{
public:
    ErrorLoad(const char * Text,int l,const char * t2="") :
    Error(LOAD_ERROR,"Load error : ",Text,"\n\tline number :",l,", ", t2) {}
};

class ErrorExec : public Error
{  
 public:
  ErrorExec(const char * Text,int l) :
    Error(UNKNOWN,"Exec error : ",Text, "\n   -- number :", l)  {}
};

class ErrorInternal : public Error
{  
 public:
  ErrorInternal(const char * Text,int l,const char * t2="") :
    Error(INTERNAL_ERROR,"Internal error : ",Text, "\n\tline  :",l,", in file ", t2)  {}
};
class ErrorAssert : public Error
{  
 public:
  ErrorAssert(const char * Text,const char *file,const int line) :
    Error(ASSERT_ERROR,"Assertion fail : (",Text, ")\n\tline :", line,", in file ",file)  {}
};


class ErrorMemory : public Error
{ public:
  ErrorMemory(const char * Text,int l=0) : 
    Error(MEM_ERROR,"Memory Error : ",Text," number: ",l)  {}
};

class ErrorExit : public Error
{
  int codeexit;
public:
  ErrorExit(const char * ,int l) :
    Error(NONE,"exit","(","",l,")"), codeexit(l)   {}
    // the exit code fo freefem++ is given by l 
  int errcode() const{return codeexit;}
};

#endif
