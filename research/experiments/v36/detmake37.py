def diversity37():
    add(' Band(){RNG gen(',inc('../v37/groups'))
    add('  double inv=INV_B/unit;ev/=unit;eta/=unit;','  groups.init(bins);')
    rep('int counts[256]={};double floor=low-margin;', 'int counts[411]={};double floor=low-margin-groups.bonus[0]/bins;')
    rep('   int cap=width,minbin=255;','''   if(groups.bonus[0]&&num>width){
    for(int a=0;a<num;a++)groups.cls[a]=category(x,k,a);
    groups.modify(cutbin,num,counts);
   }
   int cap=width,minbin=255+groups.bonus[0];''')
