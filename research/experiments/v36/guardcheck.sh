set -eu
python3 verifyclock.py > graphclockverify.log
python3 builder.py shortclock
python3 packseq.py "$D/shortclock.cpp" "$D/checkguard.cpp"
cmp "$D/checkguard.cpp" "$D/guardpacked.cpp"
echo 'Reproduced the exact compact source'
wc -lc "$D/shortclock.cpp" "$D/guardpacked.cpp"
shasum -a 256 "$D/shortclock.cpp" "$D/guardpacked.cpp"
