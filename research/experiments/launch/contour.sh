set -eu
D=research/experiments/launch
bash "$D/make.sh" contour
bash "$D/test.sh" contours wide main:contour track:contour,VALUE=1.0 heavy:contour,VALUE=.86,POT=1.1,UPDATES=2 static:contour,VALUE=.84,UPDATES=0 local:contour,VALUE=.78,POT=.28,MIX=1,UPDATES=1
