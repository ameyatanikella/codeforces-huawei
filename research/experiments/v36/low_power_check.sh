# A timed review on a nearly empty laptop can take substantially longer.
if command -v pmset >/dev/null 2>&1;then
  power=$(pmset -g batt 2>/dev/null || true)
  level=$(printf '%s\n' "$power" | sed -nE 's/.*[[:space:]]([0-9]+)%;.*/\1/p' | head -1)
  if [[ -n "$level" && "$level" -le 5 && "$power" == *"discharging"* ]];then
    echo "Charge falling at $level%, stopped before launching next batch." >&2
    return 75
  fi
  if [[ -n "$level" && "$level" -le 16 ]];then
    if [ "$level" -le 10 ];then export WORKERS=1;elif [ "${WORKERS:-4}" -gt 2 ];then export WORKERS=2;fi
    echo "Charge at $level%, restricting timing run to $WORKERS workers." >&2
  fi
fi
