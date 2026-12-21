def code(arm,h,l,more=''):
 a=['1']*22
 for i in h:a[i]='2'
 for i in l:a[i]='0'
 return arm+':GRID='+''.join(a)+more
if __name__=='__main__':
 print(code('rolling',[2,3,15,16,18,19],[6,7,12,20]),code('rolling',[2,11,13,15,21],[0,3,7,10,12,14,18]),code('rolling',[13,16,19],[0,6,7,12,14,20]),code('rolling',[2,9,15],[6,7,12,20],':ROWS=0'))
