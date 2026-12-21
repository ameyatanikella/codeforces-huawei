from gradient import names
from spectrum_results import design,evaluate
import sys
# Fix a small set of two-way contrasts before the first observation.
pairs="""rate+slope rate+filterStep rate+sample rate+earlyFan rate+lateFan rate+origin
rate+loose rate+extend rate+target rate+rebate weight+cap weight+loose
weight+extend extend+loose loose+cap cuts+shortlist earlyDepth+extend
lateDepth+extend expiry+aversion expiry+lifetime lifetime+memoExtra
old+memoryRamp old+coal old+earlyFan old+lateFan fanWidth+earlyFan
fanWidth+lateFan earlyFan+lateFan earlyDepth+earlyFan lateDepth+lateFan
rebate+hurdle rebate+stopRelief rebate+weight taxStart+taxEnd
taxStart+origin target+fade target+pressure target+rebate""".split()
def get(tags):return design(tags,names,pairs,'gradient')
if __name__=='__main__':
 tags=sys.argv[1:]
 a,h=get(tags)
 evaluate(a,names,tags,'high versus low')
 evaluate(h,pairs,tags,'joint terms')
