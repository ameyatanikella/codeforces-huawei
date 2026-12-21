exec((Path(__file__).parent/'echo.py').read_text())
a=s.index(' horizon=atoi')
b=s.index(' invK=stepK;',a)
s=s[:a]+''' horizon=60;minDepth=0;modeMemo=1;allowance=.05;chainCut=1.;
'''+s[b:]
