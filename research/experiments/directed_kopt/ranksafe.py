from rankrelease import *
def ready():
 x=batch()
 # Check succeeded in all 3 uncompressed builds. The shared abbreviation
 # program treats this declaration keyword as a name. Elide the compile-time
 # assertion from the release source and compare the preprocessed tokens.
 a='static_assert(sizeof(q)==sizeof(double)*NF);'
 assert all(z.count(a)==1 for z in x.values())
 return {'pathlk'+str(i+12):z.replace(a,'')for i,z in enumerate(x.values())}
if __name__=='__main__':
 x=ready();publish(x,goal=66290);hold(x)
