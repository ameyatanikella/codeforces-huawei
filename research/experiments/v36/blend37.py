"""Standalone interleaving treatment without the timing counters."""
exec(open('v37base.py').read())
def schedule37(style=2,tracks=5,pieces=15,span=51,temp=.48,period=32768,start=.35,stop=.945):
    global s
    body=inc('../v37/interleave')
    # Substitute literal choices. Preserve the chosen policy's PRNG usage.
    body=body[:body.index(' int tracks=')] + f''' static constexpr int tracks={tracks},pieces={pieces},span={span};
 static constexpr double temp={temp},age=.88;
''' + body[body.index(' int choose('):]
    if style==0 or style==1:
        choice='i%k' if style==0 else 'gen.range(k)'
        body=body[:body.index('  int tail[Q]')] + '  for(int i=0;i<m;i++)members[i]='+choice+';\n' +body[body.index('  return m;'):]
    else:
        body=body[:body.index('   if(style==0)')]+body[body.index('    double best=bad;'):].replace('   }\n   members[i]','   members[i]')
        val={2:'sep>=0?-sep:-1000+sep',3:'-abs(sep-1.25*k)+(sep<0?-10.:0.)+3*shock[gen.next()&65535]',4:'min(2.,sep/k)+.4*min(5,i-at[j])-.35*d[j]+shock[gen.next()&65535]*1.1'}[style]
        body=body[:body.index('     double val;')]+f'     double val={val};\n'+body[body.index('     if(!d[j])'):]
        if style!=4:body=body.replace(',at[Q]={}','').replace('at[pick]=i;','')
    body=body.replace(',baseline;',';')
    add('static void anneal(State&s,RNG&rng,double deadline',body)
    add(' static Pivot dual;RNG pivotRng(rng.s^0xabb195c18ULL);',' RNG weaveRng(rng.s^0x9137581ULL);')
    add('   if(mainPass&&shortlist&&frac>=.08+memory0.seen*.15)memory0.update(s);',f'''   if(soft&&frac>={start}&&frac<{stop}&&!(iters&{period-1}))
    accepted+=weave.drive(s,&win,weaveRng,price,pressure,1./invT);''')
