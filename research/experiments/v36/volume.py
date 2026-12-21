exec(open("adjusted.py").read())
add("static void edgePrices(double t)",inc("volume"))
rep("toll=.15;slotPrices();","toll=.15;slotPrices();if(N>=50)volume.adjust();")
