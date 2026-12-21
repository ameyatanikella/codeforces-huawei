"""Reuse the independent reader and scoring protocol but use the exact v36d DP."""
from pathlib import Path
src=Path('testProjection.py').read_text()
src=src.replace("arms=['trellis','indexed',*args]","arms=['zipctrl37',*args]").replace("y=n['trellis']","y=n['zipctrl37']").replace("a=='indexed'","a=='ziptest37:ZIPROWS=0'")
exec(src)
