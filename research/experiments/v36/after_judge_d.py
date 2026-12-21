"""Follow-up to the between-family associations from earlier builds."""
from heterogeneity import points, attributes, analysis
import csv
from pathlib import Path

def followup():
    pairs=[('v36d','v27b'),('v36d','v36c'),('v36c','v27b'),('v36','v27b')]
    series={a+'-'+b:[x-y for x,y in zip(points(a),points(b))]for a,b in pairs}
    stats=list(analysis(series,attributes()))
    out=Path('../../results/v36d/response.csv')
    with out.open('w',newline='') as f:
        w=csv.DictWriter(f,list(stats[0]));w.writeheader();w.writerows(stats)
    print('effect attribute r rank low high bottom7 top7')
    for r in stats:
        if r['effect'].startswith('v36d'):
            print(r['effect'],r['attribute'],*[round(r[k],4) for k in ['r','rank_r','loo_min','loo_max','bottom7','top7']])
if __name__=='__main__':followup()
