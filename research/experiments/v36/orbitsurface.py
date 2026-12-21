from orbitparams import *
import ast
s=Path('surface.py').read_text().replace("names='active memory target final price persist onset warm gate hard pressure pref crossed fan beam live prior gap block glue width degree'.split()", "from orbitparams import names").replace('policy','orbit').replace('fullhist','vstar')
s=s[:s.index('  path=root/')]+'  feat=[[0]]\n'+s[s.index('  def get('):]
exec(s)
