//============================================================================
// Version label for SeaBird
//
// The makefile passes in GIT_COMMIT and GIT_DATE, the short id and date of the
// latest Git commit, when it compiles model.cpp. If Git is not available, the
// label says so instead of showing an old version.
//============================================================================

#ifndef VERSION_H_
#define VERSION_H_

#ifdef GIT_COMMIT
  #define SOURCE_CONTROL_REVISION GIT_COMMIT
  #define SOURCE_CONTROL_DATE GIT_DATE
  #define SOURCE_CONTROL_YEAR std::string(GIT_DATE).substr(0,4)
#else
  #define SOURCE_CONTROL_REVISION "unknown"
  #define SOURCE_CONTROL_DATE "unknown"
  #define SOURCE_CONTROL_YEAR std::string(__DATE__).substr(7)  // year it was compiled
#endif

#endif
