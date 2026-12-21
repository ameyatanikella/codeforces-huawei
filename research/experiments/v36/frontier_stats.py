"""Development only. Compare adjacent steps and the two statistical builds to v36."""
from factorc import analyze
analyze('core01',{'graph':[('statcontact','statwalk')],
                  'side':[('aimslotb','statwalk')],
                  'length':[('steersmall','aimslotb')],
                  'both':[('steersmall','statwalk')],
                  'history':[('statwalk','v36')],
                  'directed':[('aimslotb','v36')],
                  'common_motion':[('steersmall','v36')]})
