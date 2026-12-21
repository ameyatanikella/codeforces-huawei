exec(open("rolling.py").read())
exec(open("seal.py").read())
clean()
# Combine the directions without extreme levels.
preset("1122110011110112212201",{0:4,2:1.92,3:.041,4:.645,5:.757,6:.43,7:.04,9:.976,12:1,13:6,14:.818,15:.858,18:4,19:.79,20:331,21:17},dict(ROWS=1730,BEG=.417))
tmp=measure()
