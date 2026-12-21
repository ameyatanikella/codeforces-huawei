"""Install the locked choice after its old-release-only decision has been replayed."""
import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / 'tools'))
from cfbench import CF, HERE, RESEARCH, sha
from cfbench.families import load_config

def main():
    selection=json.loads((RESEARCH/'results/cf_local/selection.json').read_text())
    choice=selection["choose"]
    assert choice in ("lock","prior")
    src=CF/("families_"+choice+".json")
    assert sha(src)==selection["sha"]
    config=load_config(src)
    assert config["engine"]=="physical"
    assert [d["profile"] for d in config["profiles"]]==list(range(1,26))
    assert all(d["slot"]==d["profile"] and 1<=d["n"]<=500 for d in config["profiles"])
    dest=HERE/'profiles.json'
    if not dest.exists():
        with dest.open("xb")as f:f.write(src.read_bytes())
    assert sha(dest)==sha(src) and load_config()==config
    print("Installed",choice,sha(dest),dest)

if __name__=='__main__':main()
