set -eu
D=research/experiments/meridian
export WORKERS=${WORKERS:-6} CLOCKED=1
for arm in failure failureN agenda agendaN;do
 python3 $D/audit.py ${arm}Aud dag4147:2,wide38681:2,tests:all,ex:all .36 0,1,2,4,8,16,32,64,128,256,133,183,217,379,511,512,1024,1040,256,2047
done
python3 $D/panel.py cache1 dag4147:2,wide38681:1 2.0 69248897 dunlin pricing:0 apexr1a north1 mr07 direct:9 direct:0 agenda:0 agenda:1 agenda:2 agenda:4 agenda:8 agenda:16 agenda:32 agenda:64 agenda:128 agenda:256 agenda:512 agenda:1024 agendaN:0 agendaN:256 agendaN:1024 failure:0 failure:1 failure:2 failure:4 failure:8 failure:16 failure:32 failure:128 failure:256 failureN:0 failureN:2 failureN:128
