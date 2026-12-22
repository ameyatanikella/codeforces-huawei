import numpy as np,glob,sys
S='/private/tmp/claude-501/s/648241982013/scratchpad/'
D=np.concatenate([np.fromfile(f,dtype=np.float32).reshape(-1,10) for f in glob.glob(S+'nodes_*.bin')])
lev,room,low,frac,kind,room0,tr,sv,ok,t=D.T
top=lev==0;print('nodes',len(D),'top calls',top.sum(),'success',ok[top].mean(),'nodes per call',len(D)/top.sum())
T=t[top].sum();print('time per top call',t[top].mean(),'success calls',t[top&(ok>0)].mean(),'failed',t[top&(ok==0)].mean(),'share of time in failed calls',t[top&(ok==0)].sum()/T)
print('memo/forbidden exits',(tr<0).mean())
print('level: nodes, P(success), mean time, share of top time spent inside nodes of this level')
for l in range(13):
    m=lev==l
    if m.sum():print(l,m.sum(),'%.3f'%ok[m].mean(),'%.0f'%t[m].mean(),'%.3f'%(t[m].sum()/T))
print('kind (0 top,1 improving go-on,2 best,3 backup)')
for k in range(4):
    m=kind==k
    if m.sum():print(k,m.sum(),'%.3f'%ok[m].mean(),'%.3f'%(t[m].sum()/T))
