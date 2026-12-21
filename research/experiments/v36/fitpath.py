from pathlib import Path
s=Path('fit.cpp').read_text()
i=s.index(' bool yes');j=s.index(' for(int a=1;a<argc;a++)')
s=s[:i]+''' bool yes[D]={};
 if(mode==0)fill_n(yes,D,true);
 if(mode==1)for(int a:{0,1,2,3,4,5,6,9,10,11,15,16,18,21,24,25,26,27})yes[a]=true;
 if(mode==2)for(int a:{0,1,2,4,11,15,21,24,27})yes[a]=true;
 if(mode==3)for(int a:{0,1,2,3,4,5,6,10,11,12,13,15,17,21,27})yes[a]=true;
''' +s[j:]
s=s.replace('getenv("UNTIL")):6;', 'getenv("UNTIL")):500;').replace(':.28',':.12').replace('=.28*a/','=.11*a/')
import os
Path(os.environ['D'],'fitpath.cpp').write_text(s)
