"""Test the independent main search mechanisms together without a separate core."""
from price import transform as live
from front import root,base
import pop,alt
d=root/'bin/v43_study'
if __name__=='__main__':
 (d/'relay.cpp').write_text(live(alt.transform()))
 (d/'group.cpp').write_text(live(pop.make()))
