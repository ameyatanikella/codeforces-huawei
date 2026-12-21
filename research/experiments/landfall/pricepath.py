from build import *
def coherent(s):
 # Use the same currency as the current walk for the predicted change
 # in the token bill when pricing a link. This affects ordering only.
 a=s.index('static void rerank(')
 b=s.index('static double initialExtraPrice',a)
 body=s[a:b].replace('State&s,int u){','State&s,int u,double price){\n double invC=INV_B*price;')
 body=body.replace('dCv)*INV_B','dCv)*invC').replace('dCu)*INV_B','dCu)*invC').replace('r*INV_B','r*invC')
 s=s[:a]+body+s[b:]
 s=replace(s,'     rerank(s,u);','     rerank(s,u,price);')
 s=replace(s,'     rerank(s,(u+1)%N);','     rerank(s,(u+1)%N,price);')
 return s
def elastic(s):
 # A quadratic extra cost has derivative proportional to the fraction
 # of the budget in use. The unpenalized objective still selects BEST.
 return replace(s,'price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd);','price=1.0+initprice*extra*max(0.0,1.0-frac/pEnd)*min(1.,s.cost*INV_B);')
save('tollway',coherent(base))
save('tidal',elastic(base))
