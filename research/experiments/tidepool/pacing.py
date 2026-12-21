from pathlib import Path
d=Path(__file__).parent
s=(d/'work.py').read_text()
s=s.replace('metereddy','paceeddy').replace('clock_t start','long long start').replace('clock()','nanosecondsUsed()').replace('CLOCKS_PER_SEC','1000000000').replace("'''long long calls","'''static long long nanosecondsUsed(){return chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now().time_since_epoch()).count();}\nlong long calls")
exec(s)
