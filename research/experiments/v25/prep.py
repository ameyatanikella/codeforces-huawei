from pathlib import Path
for q in 'validation.sh default_time.py oracle.py paired.py measure.py verify_orders.py final.sh replay.sh replaycheck.sh'.split():
 s=Path('../v24',q).read_text().replace('c++20','c++23').replace('ic24','ic25').replace('v24','v25').replace('v23','v24').replace('746320','516755').replace('world24','world25').replace('shift.py 24','shift.py 25').replace('24244','25255')
 if q=='final.sh':
  s=s.replace('cp standard.csv ../../results/scorecards/v25_default_time.csv','python3 verify_orders.py | tee verify_orders.log\npython3 paired.py confirm.csv standard.csv |tee paired.log\npython3 paired.py standard.csv |tee paired_default.log')
 if q=='replay.sh':s=s.replace('python3 transfer.py\npython3 component.py\n','')
 Path(q).write_text(s)
s=Path('../v24/verify.cpp').read_text().replace('22050323','517383')
s=s.replace('   prepareIncoming();','''   prepareIncoming();extension=.00075;''').replace('room,1.,1e-6);','room,1.,1e-6,5);')
s=s.replace('   for(int it=0;it<2000;it++){','''   for(int it=0;it<2000;it++){''')
s=s.replace('     bool accepted=pairStep', '''     ll originalBudget=B;
     B=it%5?originalBudget:tracked.cost+max(0LL,attempt.dC);
     bool accepted=pairStep''')
s=s.replace('     int violations=0;', '''     B=originalBudget;
     int violations=0;''')
s=s.replace('     }else{\\n      ++paired;', '     }else{\\n      ++paired;')
Path("verify.cpp").write_text(s)
