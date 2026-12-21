exec(open('b7.py').read().rsplit('put()',1)[0])
rep('     balance(fracT*scal,mass,rounds);','     if(mass>0)balance(fracT*scal,mass,rounds);')
put()
