from workshop import *
def body(audit=False):
 z=(d/'carve.inc').read_text()
 z=z.replace(' PICK',(d/'carve_pick.inc').read_text())
 z=z.replace(' AUDIT',(d/'carve_audit.inc').read_text()if audit else '')
 z=z.replace(' DIAG',' ll tested=0,audited=0;'if audit else '')
 return 'HX\n'+z
def lab():
 z=safe(dunlin());hdr='int main(){';k=z.index(hdr)
 z=z[:k]+body(True)+z[k:]
 k=z.index(' vector<pair<string,vector<int>>>seeds;',z.index(hdr))
 z=z[:k]+(d/'carve_lab.inc').read_text()+z[k:]
 assert z.count('{')==z.count('}')
 return z
if __name__=='__main__':
 save('carve',lab())
