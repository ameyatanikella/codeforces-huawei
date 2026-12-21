# Explore alternatives that deviate once from the greedy chain. If a
# backup fails, its descendants cannot branch again, but the ancestors
# of the original chain may still use their own second-ranked move.
change('    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;', '''    if(chainStep(s,w,backup,credit,price,pressure,depth-1))return true;
    retried=false;''')
