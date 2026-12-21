# Install the same weight schedule as the pilot in a clean packing build.
code=(d/'weights.inc').read_text()
code=code.replace('amount=atof(envs("AMOUNT",".25"));stop=atof(envs("STOP",".45"));rounds=atoi(envs("ROUNDS","4"));','amount=.25;stop=.45;rounds=4;')
s=s.replace('static void anneal(',code+'\nstatic void anneal(')
steps=(d/'weights.py').read_text()
exec(steps[steps.index("s=s.replace(' double nextMerge="):])
