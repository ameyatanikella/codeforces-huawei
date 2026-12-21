from build import *
def ready():
 a=(D/'fit.cpp').read_text().split(' void eval(')[0]+(D/'stayfit.inc').read_text()
 compile_one('stayfit',a,['-fno-math-errno'])
def model(k):
 with (D/f'stay_model{k}.txt').open('w')as f:sp.run([B/'stayfit',B/'staytrain.bin',B/'stayval.bin',str(k)],stdout=f,check=True)
if __name__=='__main__':
 ready()
 with concurrent.futures.ThreadPoolExecutor(2)as pool:list(pool.map(model,[0,1]))
