# !/bin/bash

set -e

make clean
make
make run
python get_latency_proportion.py