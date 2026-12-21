 // Compress extreme net link values during part of the search.
 vector<uint32_t> rawEdges;
 double low=atof(envs("BEG",".04")),finish=atof(envs("FIN",".71"));
 double floorLoss=atof(envs("FLOOR",".24")),capGain=atof(envs("CEIL","2."));
 double strength=atof(envs("BEND",".68")),nextMap=low;
 if(soft)rawEdges=SR;
 auto rescale=[&](double mag){
  if(!mag)SR=rawEdges;
  for(int u=0;u<N;u++)for(int v=0;v<N;v++){
   int j=u*N+v;
   unsigned z=rawEdges[j];int g=z&131071,r=z>>17;
   if(mag){
    double x=(g*.001*s.invQG-r*.000002-res[u]-bid[v])/scale;
    double d=mag*(clamp(x,-floorLoss,capGain)-x)*scale;
    int g2=clamp(g+int(d*1000/s.invQG),0,100000);
    r=clamp(r-int((d-(g2-g)*s.invQG*.001)*500000.),0,1000);
    g=g2;SR[j]=g+(r<<17);
   }
   junction[u][v]=g+(r<<19);
  }
  bending=mag!=0.;
  fullGEi(s.p,s.Gi,s.Ei);s.syncGE();
 };
