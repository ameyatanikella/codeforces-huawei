from pathlib import Path
p=Path('confirmB.sh')
s=p.read_text().replace('python3 freshB.py','python3 packC.py\ng++ -std=c++20 -march=native -O3 -Wall compactC.cpp -o "$BINDIR/v33c"\npython3 freshB.py').replace('v20,v27b,v33b ','v20,v27b,v33b,v33c ').replace('python3 pairedB.py','python3 pairedC.py confirmB.csv |tee breakdownC.log\npython3 pairedB.py')
p.write_text(s)
