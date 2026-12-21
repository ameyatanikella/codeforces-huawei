"""The control extracts the unchanged v36d Band and the common input snapshot."""
from pathlib import Path
code=Path('casepost.py').read_text()
assert code.count('casebase')==4,code.count('casebase')
exec(code.replace('casebase','dpost37'))
