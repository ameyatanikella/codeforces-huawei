# Freeze the two-stage repair scheme for the multi-seed test. No
# continuous parameters are chosen from the preliminary test scores.
exec((Path(__file__).parent/'burst.py').read_text())
a=s.index(' const double factorR=atof')
b=s.index(' invK=stepK;',a)
s=s[:a]+''' constexpr double factorR=.86,sw=.52;
 constexpr int expire=4,small=4,late=6,spanR=6,inside=7,margin=14;
'''+s[b:]
s=s.replace('static int compactDepth,nearWidth;\nstatic double fadeLoss;', 'static int nearWidth;')
change(' swap(coalFwd,coalBwd);', ' swap(coalFwd,coalBwd);memset(lastTrial,0,sizeof lastTrial);') if ' swap(coalFwd,coalBwd);' in s else None
