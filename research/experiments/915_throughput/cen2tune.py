import json,sys
d=json.load(open(sys.argv[1]))
print(','.join(f'{k}={v[2]:.4g}' if not v[3] else f'{k}={int(v[2])}' for k,v in d.items()))
