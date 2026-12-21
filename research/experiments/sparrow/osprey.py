from kestrel import *
from merlin import merlin
def flex(z):
 return z.replace('   double frac=(t-start)*invDur;fraction=frac;', '''   double frac=(t-start)*invDur;fraction=frac;
   layers=frac<.45?5:13;''')
def osprey():
 z=flex(raven(merlin()))
 assert 'layers=frac<' in z and 'd+=relief.add' in z and 'echo.see' in z
 return z
if __name__=='__main__':ship('osprey',osprey(),461)
