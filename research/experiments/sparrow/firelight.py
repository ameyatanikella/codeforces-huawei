"""Vary the loss threshold and the delay until the next retry."""
from workshop import *
from fireline import fire
choices=dict(waxbill=33,budgerigar=3,parakeet=17)
if __name__=='__main__':
 names=sys.argv[1:]
 if names:release({a:fire(dunlin(),choices[a])for a in names})
