def trimbench():
 global s
 if 'if(argc>1)' in s:
  cut(' if(argc>1){',' vector<pair<string,vector<int>>>seeds;')
  rep('int main(int argc,char**argv)','int main()')
 s=re.sub(r'^.*fprintf\(stderr,"SCAN[^\n]*\n','',s,flags=re.M)
 s=s.replace('static Band w;double now=BEST_F;', 'static Band w;')
def eliminate():
 # the unused component dispatcher and the two expensive post-repair passes it uses
 simplify()
 cut('static void diagram','static void mergeChains')
def measure():
 from pack import pack
 try:return pack(s)
 except AssertionError:return ''
