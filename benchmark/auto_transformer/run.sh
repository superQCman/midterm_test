# !/bin/bash

mkdir build
cd build
cmake ..
make 
make run
python get_latency_proportion.py