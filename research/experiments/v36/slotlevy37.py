"""Restore the main search guard and freeze the rank-only pricing experiment o2."""
exec(open("v37base.py").read())
add('static void slotPrices(){',inc('../v37/ordinal'))
rep('static void slotPrices(){','static void slotPrices(){\n ordinal.init();')
rep('a[n++]=O[v]*PIN[u]-O[u]*PIN[v];','a[n++]=ordinal.effective(v,u);')
rep('envs("ORDDAG","1")','envs("ORDDAG","0")')
