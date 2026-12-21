from cftrial import variant
from squeeze import build
import sys
for name in sys.argv[1:]:
    code=variant(name,{})
    assert 'fprintf(stderr'not in code
    print(name,len(code.encode()),end=' ')
    try:build(code)
    except ValueError as e:print(name,e)
