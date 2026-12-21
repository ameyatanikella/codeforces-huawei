from pathlib import Path
d=Path(__file__).parent
raw=(d/'b27r.sh').read_text().splitlines()
s=raw[:3]+['{ bash "$D"/compile.sh tower prism dispatch; } || exit 1','true',raw[5]]
def arms(name,nums,base='arms'):
 return base+'="$base '+' '.join(name+':'+str(i) for i in dict.fromkeys(nums))+'"'
def test(name,group,batch,t,panel=0):
 x='PANEL=1,3,5,7,9,11,13,15,17,19,21,23,25 ' if panel else ''
 return f'SEED={9135500+113*len(s)} '+x+'python3 "$D"/bench.py '+name+' @"$B"/'+group+' '+str(batch)+' '+str(t)+' $arms'
def panel(label,bits,alt,k,secs):
 s.append(arms(label,[0]+[2**n for n in range(bits)]+alt))
 s.append(test(label+'B','broad',k,secs));s.append(test(label+'X','mixed',k,secs))
s.append(arms('dispatch',[536870912+k for k in (0,2,4,40,1048576,67108868,262146,268435457)])+'\n'+test('dispatchCheck','mixed',3,.84,1))
s.append(arms('prism',[33587200+k for k in (0,5,81,16385,1073741824,134217736,268435461)])+'\n'+test('prismCheck','heath',2,.81,1))
panel('tower',29,[5,17,18,20,34,36,66,68,72,260,320,580,1088,2128,4160,16388,32772,65540,1048580,1048640,2097156,2097220,268435460,268435520],1,1.66)
panel('dispatch',29,[17,20,34,68,72,129,130,132,136,2050,2114,4098,4100,4164,8194,32784,32832,32898,1048640,4194306,67108866,268435522],1,1.71)
panel('prism',0,[1, 5, 17, 65, 512, 1025, 4097, 16385, 4194304, 16777216, 67108881, 134217728, 268435456, 1073741824, 1073741841, 1140850689],2,1.68)
with (d/'b28.sh').open('x')as f:f.write('\n'.join(s)+'\n')
