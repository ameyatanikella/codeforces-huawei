set -eu
bash final_d.sh
bash held_d.sh
python3 combined_d.py |tee combined_d.log
