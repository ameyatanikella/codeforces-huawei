from sunpath import *
base={'bluejay':516,'koel':16, 'spurfowl':272}
if __name__=='__main__':
 if sys.argv[1]=='build':
  release({k:core(v)for k,v in base.items()},level=605,goal=66350)
 if sys.argv[1]=='test':
  tags=[]
  for j,(p,h) in enumerate([('ascent',0),('gully',2)]):
   tag='sunpathNew'+str(j)
   trial(tag,p,h,[k+'_min'for k in base],3.45,154781+j*401359)
   tags.append(tag)
   summary(tags)
