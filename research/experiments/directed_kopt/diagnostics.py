from transfer import *
from decide import printorder
def check(tag,arm):
 d=read([tag])
 summarize('official',official())
 a=[record(*(float(row[t]['points'])for t in ('dunlin','dunlin~','v38','v36d','spoonbill')))for row in d.values()]
 summarize(tag,a)
 printorder(tag,arm)
if __name__=='__main__':check(*sys.argv[1:3])
