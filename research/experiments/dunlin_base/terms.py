from pairsummary import *
def coef(k):
 a=model()[k,1]
 w={x:y/(a['rank']+a['paid'])for x,y in a.items()}
 return [round(x,4)for x in [w['rank']+w['credit'],w['dearth'],w['second'],w['weak_old'],w['delta'],w['bill'],w['costWide'],w['tiny'],w['changed']-.30*w['rank'],w['past'],[.3111,.2361,.1785][k]]]
if __name__=='__main__':
 for k in range(3): print(k,coef(k))
