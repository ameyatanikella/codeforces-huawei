exec(open('rapid.py').read())
exec(open('minimize.py').read())
trimbench();eliminate();frozen({})
tmp=measure();(base/'compressed.cpp').write_text(tmp)
