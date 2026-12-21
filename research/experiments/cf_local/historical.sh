# Functions for applying the already locked selection procedure to exact historical builds.
view() {
  python3 history_views.py "$@"
}
history_fit() {
  CF_LOCAL_DIR="$D/historical" python3 "$@"
}
