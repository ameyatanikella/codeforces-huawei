// Used only for local work-rate simulation. The solver remains responsible
// for its CPU stop, wall guard and the scheduling of its search phases.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <ctime>
namespace cf_meter {
inline double setting(const char* name,double otherwise) {
    const char* p=std::getenv(name);
    return p ? std::atof(p) : otherwise;
}
struct Meter {
    const double speed=setting("CF_RATE",1.), share=setting("CF_SHARE",1.);
    const double quantum=setting("CF_QUANTUM",1./64);
    double work=0;
    double wall(std::clock_t start) {
        work=double(std::clock()-start)/CLOCKS_PER_SEC*speed;
        return work/share;
    }
    double observed() const {
        return quantum>0 ? std::floor(work/quantum+.5)*quantum : work;
    }
    ~Meter(){
        // Time also includes setup, output and work since the final stop check.
        work=double(std::clock())/CLOCKS_PER_SEC*speed;
        std::fprintf(stderr,"\nCF_METER %.8f %.8f %.8f\n",work,work/share,observed());
    }
};
static Meter meter;
}
