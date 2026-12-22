// Force-included before any solver: every clock the solver can read returns
// retired instructions / SIMRATE, i.e. judge-equivalent seconds.
#pragma once
#include <bits/stdc++.h>
#include <libproc.h>
#include <sys/resource.h>
#include <unistd.h>
namespace simclk{
inline double rate(){static double r=getenv("SIMRATE")?atof(getenv("SIMRATE")):5.3e9;return r;}
inline double now(){rusage_info_v4 r;proc_pid_rusage(getpid(),RUSAGE_INFO_V4,(rusage_info_t*)&r);return (double)r.ri_instructions/rate();}
}
namespace std{namespace chrono{
struct simclock{typedef nanoseconds duration;typedef duration::rep rep;typedef duration::period period;typedef chrono::time_point<simclock,duration> time_point;static constexpr bool is_steady=true;
static time_point now()noexcept{return time_point(duration((long long)(simclk::now()*1e9)));}};
}}
static inline clock_t simclock_c(){return (clock_t)(simclk::now()*CLOCKS_PER_SEC);}
#define steady_clock simclock
#define high_resolution_clock simclock
#define clock() simclock_c()
