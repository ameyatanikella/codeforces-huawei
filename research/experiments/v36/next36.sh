set -u
for script in "$@";do
  date -u;echo "$script"
  bash "$script.sh" > "$script.log" 2>&1
  echo "$?";tail -4 "$script.log"
done
date -u
