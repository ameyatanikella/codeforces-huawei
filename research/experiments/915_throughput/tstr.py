import sys,json
d=json.load(open(sys.argv[1]));only=sys.argv[2].split(',') if len(sys.argv)>2 else None
print(','.join(f'{k}={v[2]:g}' if v[3] else f'{k}={v[2]:.5g}' for k,v in d.items() if not only or k in only))
