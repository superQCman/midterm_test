# !/bin/bash

set -e

rm -rf build
mkdir build
cd build
cmake ..
make 
make run
python get_latency_proportion.py