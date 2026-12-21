from rook import *
def martin():
 z=scaleHistory(activate(chronrelease(build(),5)))
 z=z.replace('deep=N>=120&&cur.cost<=B&&mobility>.18*N*N&&M<3*N;', 'deep=N>=150&&cur.cost<=B&&mobility>.37*N*N&&M<2*N;')
 # Keep a long first run and make the late repair phase a little shorter.
 z=z.replace('double allotted=deep?.13:0.;','double allotted=deep?.105:0.;')
 assert 'chronicle.active=' in z and 'stamp0' in z
 return z
if __name__=='__main__':
 if len(sys.argv)>1:ship('martin',martin(),int(sys.argv[1]))
 else:(b/'martin.cpp').write_text(safe(martin()))
