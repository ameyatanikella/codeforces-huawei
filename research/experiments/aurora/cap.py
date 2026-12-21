# Only store predecessor and last vertex in retained layers.
change('  vector<vector<St>>lay(N+1);','''  vector<vector<pair<int16_t,int16_t>>>trace(N+1);
  vector<vector<St>>lay(2);''')
change('   auto&curL=lay[k];auto&nxtL=lay[k+1];','''   auto&curL=lay[k&1];auto&nxtL=lay[!(k&1)];nxtL.clear();''')
change('   if(nxtL.empty())return{};', '''   if(nxtL.empty())return{};
   if(nxtL.size()>MAX_ST){
    nth_element(nxtL.begin(),nxtL.begin()+MAX_ST,nxtL.end(),[](const St&a,const St&b){return a.val>b.val;});
    nxtL.resize(MAX_ST);
   }
   trace[k+1].reserve(nxtL.size());
   for(auto&v:nxtL)trace[k+1].emplace_back(v.last,v.parent);''')
change('MAX_ST=24000','MAX_ST=24000')
change('      if((int)nxtL.size()>=MAX_ST)return{};', '      if((int)nxtL.size()>=HSIZE*3/4)continue;')
change('auto&fin=lay[N];','auto&fin=lay[N&1];')
change('ord[k-1]=lay[k][ci].last;ci=lay[k][ci].parent;', 'ord[k-1]=trace[k][ci].first;ci=trace[k][ci].second;')
# Each parent can emit at most twenty active jobs and one expiring job.
change('HSIZE=1<<17','HSIZE=1<<20')
change('>>(64-17)', '>>(64-20)')
change('      if((int)nxtL.size()>=HSIZE*3/4)continue;', '')
