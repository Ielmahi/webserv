// =============================================================================
//  src/cgi/CgiExecutor.cpp
//  OWNER: [oachbani]
//
//  Optional helper module. Use it to keep CgiSession.cpp from getting huge:
//  put the fork/execve plumbing here as free functions and call them from
//  CgiSession::start(). Keep CgiSession focused on lifecycle + I/O.
//
//  If you'd rather inline everything in CgiSession.cpp, leave this file
//  empty (it's still in the Makefile so the build stays consistent).
// =============================================================================

// TODO [oachbani]: optional helpers, e.g.:
//
//   namespace cgi {
//       // converts buildEnv() string list -> char*[] for execve()
//       std::vector<char*> envToCArray(const std::vector<std::string>& env);
//
//       // builds argv: { interpreter, script_path, NULL }
//       std::vector<char*> buildArgv(const std::string& interpreter,
//                                    const std::string& script);
//
//       // executes the child path of fork(): dup2 + chdir + execve
//       void runChild(int pipe_in_read, int pipe_out_write,
//                     const std::string& script,
//                     const std::string& interpreter,
//                     const std::vector<std::string>& env);
//   }
