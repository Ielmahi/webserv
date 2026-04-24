// =============================================================================
//  src/cgi/CgiExecutor.cpp
//  OWNER: [oachbani]
//  PURPOSE: small helpers used by CgiSession::start().  Kept separate so the
//           fork/execve code can be unit-tested in isolation from pipe and
//           poll bookkeeping.  STUB.
//
//  Put here any helpers you want to share:
//    - buildArgv(interpreter, script) -> char** (and a matching freeArgv)
//    - buildEnvp(const std::map<std::string,std::string>&) -> char**
//    - execInChild(...) that does dup2, chdir, execve, exit(127)
//
//  [oachbani] TODO: move the execve-related subroutines out of
//  CgiSession::start() into this file once the stub there is implemented.
// =============================================================================

// Deliberately empty for now: the Makefile lists this file so nothing else
// needs to change when you start filling it in.
