# !/bin/bash

mkdir build
cd build
cmake ..
make -j8
make run
cd ..
python get_latency_proportion.py