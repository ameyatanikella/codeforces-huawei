from steady import *
def push(z):
 z=one(z,'   chance=frac<.42?10:11;', '   chance=frac<.32?14:frac>.71?14:12;')
 z=one(z,'  if(shortlist && int(rng.s>>60)<15){', '  if(shortlist){')
 z=one(z,'price,pressure*min(10,win.total),carry)', 'price,pressure*min(10,win.total)+(soft?scal*.16*clamp((fraction-.07)*4.,0.,1.):0.),carry)')
 return z
def surge():return push(steady(hot(flags=31)))
if __name__=='__main__':build('surge',trial(surge()))
