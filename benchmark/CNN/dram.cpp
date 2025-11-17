#include <fstream>
#include <iostream>
#include <stdlib.h>
#include "apis_c.h"
#include "../../interchiplet/includes/pipe_comm.h"

int idX, idY;

InterChiplet::PipeComm global_pipe_comm;


int main(int argc, char** argv)
{
    idX = atoi(argv[1]);
    idY = atoi(argv[2]);
    long long unsigned int timeNow = 1;
    int size_input = 1;
    int size = 28*28;
    int64_t* size_A = new int64_t;
    std::string fileName = InterChiplet::receiveSync(0, 0, idX, idY);
    global_pipe_comm.read_data(fileName.c_str(), size_A, size_input * sizeof(int64_t));
    long long int time_end = InterChiplet::readSync(timeNow, 0, 0, idX, idY, size_input * sizeof(int64_t), 0);

    long long unsigned int true_time = 1000000;
    timeNow = true_time + time_end; 

    double* ans = new double[size];
    for(int i=0;i<size;i++){
        ans[i] = i;
    }

    fileName = InterChiplet::sendSync(idX, idY, 0, 0);
    global_pipe_comm.write_data(fileName.c_str(), ans, size * sizeof(double));
    time_end = InterChiplet::writeSync(timeNow, idX, idY, 0, 0, size * sizeof(double), 0);

    delete[] size_A;
    delete[] ans;
    
}