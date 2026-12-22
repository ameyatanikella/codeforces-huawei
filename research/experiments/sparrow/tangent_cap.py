from pathlib import Path
p=Path(__file__).parent
src=(p/'tangent_fit.cpp').read_text()
old='   for(auto &x:e.x)for(float y:x)assert(isfinite(y));'
src=src.replace(' long shortRec=0',' int clipped[K]={};\n long shortRec=0')
src=src.replace(old,'''   for(auto &x:e.x)for(int j=0;j<K;j++){
    float&y=x[j];
    assert(isfinite(y));
    float low=j==0?14.f:5.f,high=j==0?14.f:5.f;
    clipped[j]+=abs(y)>high;
    if(!j||j==4||j==5||j==6||j==28)y=clamp(y,-low,high);
   }''').replace(' return all;', ''' cout<<"winsor";for(int j:{0,4,5,6,28})cout<<" "<<j<<"="<<clipped[j];cout<<endl;
 return all;''')
with (p/'tangent_cap.cpp').open('x')as f:f.write(src)
