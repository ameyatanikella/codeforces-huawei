static FILE*samples=[](){auto f=getenv("PROBES");return f?fopen(f,"wb"):nullptr;}();
static bool simulate=false;
static int seen,batches,rows,priorwins,bestwins,freewins,mult;
static double nowFrac;
struct Choice{
 Move h;
 double val;
 float features[40];
};
static Choice candidates[32];
static int numSamples;
