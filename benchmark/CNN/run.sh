# !/bin/bash

mkdir build
cd build
cmake ..
make 
make run
cd ..
python get_latency_proportion.py