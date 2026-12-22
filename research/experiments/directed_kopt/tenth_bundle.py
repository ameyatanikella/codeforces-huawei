from ninth_bundle import *
def group():
 z=precise.narrow()
 return {75:forkwalk.build(1024),76:trim_numbers(shorten(forkwalk.build(1024,z))),77:trim_numbers(shorten(prefixpair.build(1,z)))}
if __name__=='__main__':
 assert 'checked 5181' in (j/'validate_pair.log').read_text()
 assert '1025 valid' in (j/'forkwalk.log').read_text()
 packgroup(group(),'pre10')
