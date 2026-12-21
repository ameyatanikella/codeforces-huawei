  if(probe&&numSamples){
   static State before;static WindowPenalty saved;
   before=s;saved=w;
   ll cc0=cc,ci0=ci;simulate=true;
   int enabled=0,closed=0,possible=0,all=0;
   double init=logq(double(oldKey[depth][1])*.001)-oldKey[depth][0]*INV_B-oldKey[depth][2]*.000002;
   for(int i=0;i<numSamples;i++){
    auto&a=candidates[i];auto h=a.h;
    bool chosen=h.a==more.a&&h.b==more.b&&h.c==more.c;enabled+=chosen;
    bool ok=chainStep(s,w,h,a.val,price,pressure,depth-1);
    a.features[33]=chosen;a.features[34]=ok;
    a.features[35]=ok?(s.F()-init)/scal:0;
    a.features[36]=ok?(s.cost-oldKey[depth][0])*INV_B/scal:0;
    a.features[37]=ok?(s.Ei-oldKey[depth][2])*.000002/scal:0;
    a.features[38]=ok?w.total-saved.total:0;
    a.features[39]=numSamples-i;
    fwrite(a.features,sizeof(a.features),1,samples);
    closed+=ok&&chosen;possible+=ok&&a.features[30];all+=ok;
    if(ok){s=before;w=saved;}
    else if(s.p!=before.p||w.total!=saved.total||s.cost!=before.cost||s.Gi!=before.Gi||s.Ei!=before.Ei)abort();
   }
   if(enabled!=int(more.b!=0))abort();
   ++batches;rows+=numSamples;priorwins+=closed;bestwins+=possible>0;freewins+=all>0;mult+=numSamples>1;
   cc=cc0;ci=ci0;simulate=false;
  }
