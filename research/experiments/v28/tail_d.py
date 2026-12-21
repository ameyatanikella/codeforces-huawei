put('release_d.cpp')
exec(('# Macro aliases'+Path('pack.py').read_text().split('# Macro aliases',1)[1]).replace('compact.cpp','compact_d.cpp'))
