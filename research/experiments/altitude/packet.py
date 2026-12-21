exec((d/'spring.py').read_text())
s=s[:s.index('// Given a complete permutation, force')] + (d/'packet.inc').read_text() +s[s.index('int main(){'):]
sub('descend(test,r,','settle(test,r,')
