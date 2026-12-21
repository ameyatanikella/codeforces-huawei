set -eu
bash build.sh forkrule
WORKERS=6 python3 benchb.py pair5 1.862 wave3,delta1,coast3 adjusted stages forkrule:SDEAD=.21:SLIFT=1.07:SMAX=.843 forkrule:RATE=.15:SLIFT=.95:SDEAD=.20:SMAX=1.27 forkrule:RATE=.19:SLIFT=1.07:SDEAD=.28:PAY=.1:SMAX=1.19 forkrule:SCUT=.79:SMAX=.99:SCONT=.1 forkrule:SCUT=.91:SDEAD=.21:SMAX=1.11:RATE=.145:SCONT=.06:SLIFT=.96 forkrule:SCUT=.69:SMAX=.92:RATE=.11:PAY=.12:SDEAD=.38:EXTRAC=.14 forkrule:SCUT=.38:RATE=.2:SMAX=1.35:SLIFT=1.08:SDEAD=.27
python3 stats.py pair5.csv
python3 totals.py pair5
SHORT=1 python3 strata.py pair5 forkrule
