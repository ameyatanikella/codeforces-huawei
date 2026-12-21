"""Labels for the saved randomized experiment latB/latX/latI.

The 36 columns in the log are in program order. The labels can be
checked against the surviving experimental executable using lat19_read.py.
Keep axis33 by index as it lacks an identified change to the executable.
The later experiment varying three score terms is in inclination.py.
"""
labels="""
target fade pressure taxStart taxEnd response gainControl lag
origin depthEarly depthLate extend weight loose cutoff nextK stepK expiry
gateRate gateSlope cap capStart echo echoSpan fanEarly fanLate active old coal
multi shift mirror merge axis33 feedback drift
""".split()
assert len(labels)==36
axes=[(x,)for x in labels]
