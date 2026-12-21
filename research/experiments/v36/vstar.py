exec(open("rolling.py").read())
exec(open("seal.py").read())
clean()
# Measure a stronger reliance on hot search and the lattice.
preset("1122110011110112212201",{0:3,2:2.34,3:.061,4:.74,5:.805,6:.49,7:.035,9:.987,10:.060,12:1,13:7,14:.779,15:.873,18:3,19:.75,20:270,21:17},dict(ROWS=2000,BEG=.52))
tmp=measure()
