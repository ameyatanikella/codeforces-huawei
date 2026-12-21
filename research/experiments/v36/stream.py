exec(open('rapid.py').read())
cut('// A beam over arbitrary ordered','static void polish',inc('stream'))
s=s.replace('static Band w;', 'static Stream w;')
