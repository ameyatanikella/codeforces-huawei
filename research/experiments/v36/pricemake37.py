def prices(enable=True):
    rep('static int16_t merit[505][505];',inc('../v37/prices'))
    cut(' for(int i=0;i<N;++i){\n  xc[i]=0;',' edgeScale*=INV_B;', ''' fill_n(xc,N,0);
 pricing.set(s,qq,edgeScale);
 merit=pricing.bank[0];
''')
    if enable:
        rep(' int g=-1;double low=1e5;',' int g=-1,low=100000000;')
        rep('  uint32_t e=junction[x][y];\n  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);','  int z=merit[x][y];')
    add('   if(soft&&dual.mode&&frac>=dual.start&&frac<.982&&!(iters&(dual.every-1))','   if(!(iters&8191))merit=pricing.bank[pricing.view(iters>>13,frac)];')
