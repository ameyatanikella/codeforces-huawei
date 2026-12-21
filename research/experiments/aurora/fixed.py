# Deterministic replay. Every elapsed() call advances by the same amount.
# The tested changes do not make additional calls to the clock.
s=s.replace('if(!CPU_BUDGET)return wall;', 'if(!CPU_BUDGET){static unsigned long t=0;return ++t*.0001;}')
