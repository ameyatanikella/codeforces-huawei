// Local counterfactuals. Keep the same negative caches during the
// shadow chain and undo their writes in reverse order. The successful
// replies are written only on the return path, hence never needed again.
struct QuillUndo{
 struct Write{Memo::Cell *p,x;};
 Write cache[100];int n=0;
 pair<int*,int> touch[100];int m=0,steps=0,oldSlot=0;
 bool testing=false;
 void begin(){
  testing=true;steps=n=m=0;oldSlot=chronicle.slot;
 }
 void remember(Memo::Cell&v){if(n>=100)abort();cache[n++]={&v,v};}
 void remember(int&v){if(m>=100)abort();touch[m++]={&v,v};}
 void finish(){
  while(n){auto q=cache[--n];*q.p=q.x;}
  while(m){auto q=touch[--m];*q.first=q.second;}
  chronicle.slot=oldSlot;testing=false;
 }
} journal0;
