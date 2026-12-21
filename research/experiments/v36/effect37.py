"""Pair the factorial contact and meeting policies against the v36d timer control."""
from factorc import analyze
analyze('work37',{'wall':[('watchearlier','watchrotary')],
       'meet':[('watchmeet37','watchearlier'),('watchmatch37','watchshared37')],
       'rank':[('watchshared37','watchearlier'),('watchmatch37','watchmeet37')],
       'mix':[('watchmatch37','watchearlier')],
       'lighter':[('watchmatch37a','watchmatch37')],
       'refresh':[('watchmatch37b','watchmatch37')]})
