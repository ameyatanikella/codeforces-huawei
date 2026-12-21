"""Extend Band to the size range where the ablation found gains.
Keep the unmodified Kagu behavior and random stream above that range."""
from foundry import finish
def medium_gate(z):
 z=finish(z,fast=False,timer=False,medium=True)
 x='    w.apply(cur,rng,TL*.98);'
 assert z.count(x)==1
 return z.replace(x,'''    if(N<50)w.width=360;
    w.apply(cur,rng,TL*(N<50?.967:.98));''')
