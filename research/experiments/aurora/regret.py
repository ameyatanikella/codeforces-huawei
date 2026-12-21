# Open the arc with the largest opportunity cost. The continuation
# search already gives credit for that same link, so make its choice
# of the next open endpoint consistent with the credit it used.
change('  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001);',
       '  double z=(e&524287)*.001*s.invQG-.002*((e>>19)*.001)-res[x]-bid[y];')
