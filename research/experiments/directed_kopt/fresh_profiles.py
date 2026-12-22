from balanced import build,g
if __name__=='__main__':
 from sequential import run
 run('pairreplay tenth_bundle tenth_test')
 for num in range(55,69):
  d=g/('balance'+str(num))
  if not (d/'manifest.json').exists():build([num])
