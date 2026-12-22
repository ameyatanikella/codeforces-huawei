import sys,glob,os,statistics as st
C='/Users/ameya/Downloads/files/bin/cf_local/cases/'
print('| case | N | prec pairs | window width median | 10% | share full | cost/B Crowd |');print('|--|--|--|--|--|--|--|')
for f in sorted(glob.glob(C+'plain1/*.in'))+sorted(glob.glob(C+'hyp1/h00[0-9]*.in')):
    t=open(f).read().split('\n');n=int(t[0].split()[0]);k=1+n+2*n;m=int(t[k]);w=[tuple(map(int,x.split())) for x in t[k+1+m:k+1+m+n]]
    d=sorted(b-a+1 for a,b in w);print('|',os.path.basename(f)[:-3],'|',n,'|',m,'|',d[n//2],'|',d[n//10],'|',round(sum(x==n for x in d)/n,2),'| |')
