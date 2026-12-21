model=[Path("posterior_weights.txt").read_text().strip().splitlines()[i].split(',') for i in (2,8)]
keys=(0,1,2,3,4,5,6,7,8,9,11,18,19,26)
assert all(len(v)==28 and all(float(x)==0 or k in keys+(27,)for k,x in enumerate(v))for v in model)
a=inc('observe').replace("VALUES",",\n  ".join("{"+','.join(v[j]for j in keys)+"}"for v in model)).replace("INBOUND0",model[0][27]).replace("INBOUND1",model[1][27])
add("static void anneal(State&s,RNG&rng,double deadline",a)
add('   if(mainPass&&shortlist)net.save(s,frac);','   if(mainPass&&shortlist&&!(iters&8191))observed.sample(s,frac,shortlist);')
