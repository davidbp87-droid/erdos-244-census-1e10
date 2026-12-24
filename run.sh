#!/bin/sh
set -eu
cd "$(dirname "$0")"
gcc -O3 -Wall -o census244 census244.c -lm
echo "== pilot 10^8 (count 91565351) =="
nice -n 10 ./census244 100000000 | grep -E '^(pi|CKPT X=100000000 )'
echo "== verifier =="
python3 verify.py
if [ "${FULL:-0}" = "1" ]; then
  nice -n 10 ./census244 10000000000 > /tmp/census244_new.log
  diff logs/census244.log /tmp/census244_new.log && echo "FULL census matches shipped log"
fi
echo "RUN.SH OK"
