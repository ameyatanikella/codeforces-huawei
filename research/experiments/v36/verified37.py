"""Check the exact submitted source layout recorded for each experimental arm."""
import json
from candidate37 import E,assemble
from candidate_next37 import make

def sources(name):
    record=json.loads((E/'records'/(name+'.json')).read_text())
    packer=record.get('packer','squeeze')
    rebuild={'squeeze':assemble,'micro37':make}[packer]
    output=rebuild(name,True)
    if record!=output[0]:raise ValueError('Source changed for '+name)
    return output
