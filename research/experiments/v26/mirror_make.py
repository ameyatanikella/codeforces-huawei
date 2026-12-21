from pathlib import Path
s=Path('shift.py').read_text().replace("root=Path(os.environ.get('BINDIR','/tmp/ic26'))/('world%d'%step)/['ind','risk','block','tight','mix'][kind]", "root=Path(os.environ['BINDIR'])/'direct'")
s=s.replace(' ctx=L;C=0',''' O=[max(1,min(x,10000))for x in O]
 L=1500;z=[L]*N
 ctx=L;C=0''')
s=s.replace('if __name__', r''' root=root.parent/'mirror'
 root.mkdir(exist_ok=True,parents=True)
 out2=out[:1]+[f"{v.split()[0]} {P[i]} {O[i]} {L}" for i,v in enumerate(out[1:N+1])]
 for m in [sr,rr]:out2.extend(' '.join(x)for x in zip(*(v.split()for v in m)))
 out2+=[str(M)]+[f'{b} {a}' for a,b in sorted(edges)]+[f'{N+1-b} {N+1-a}'for a,b in win]
 (root/name.name).write_text('\n'.join(out2)+'\n')
if __name__''')
Path('mirror_gen.py').write_text(s)
s=Path('release.cpp').read_text()
assert s.count('   if(!m.type&&int(rng.s>>38&15)<4)')==1
Path('noRepair.cpp').write_text(s.replace('if(!m.type&&int(rng.s>>38&15)<4)', 'if(false)'))
assert s.count('weightR=.9;limitR=.5;pruneR=.7;')==1
Path('noCredit.cpp').write_text(s.replace('weightR=.9;limitR=.5;pruneR=.7;', 'weightR=0;limitR=0;pruneR=0;'))
s=Path('bench.py').read_text()
s=s.replace('            d=dict(x.split', '''            target=base/'mapped'/(path.stem+'_'+path.parent.name+'_'+arm+'.out')
            target.write_text(Path(f.name).read_text())
            d=dict(x.split''')
Path('mirror_bench.py').write_text(s)
