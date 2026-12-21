exec((Path(__file__).parent/'fork.py').read_text())
a=s.index(' forks=atoi(envs(')
b=s.index(' invK=stepK;',a)
s=s[:a]+''' forks=4;share0=.45;cutRate=.72;banTime=7;fraction0=.54;expand0=1.22;
'''+s[b:]
