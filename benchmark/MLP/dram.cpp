#include <math.h>

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <nlohmann/json.hpp>
#include <random>
#include <thread>
#include <vector>

#include "apis_c.h"
#include "../../interchiplet/includes/pipe_comm.h"
using json = nlohmann::json;

InterChiplet::PipeComm global_pipe_comm;

bool readDataFromJSON(const std::string& filename, std::vector<std::vector<double>>& x_train,
                      std::vector<std::vector<double>>& x_test,
                      std::vector<std::vector<double>>& y_train,
                      std::vector<std::vector<double>>& y_test) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening JSON file." << std::endl;
        return false;
    }

    json data;
    file >> data;

    return true;
}

int main(int argc, char** argv) {
    int src_x = atoi(argv[1]);
    int src_y = atoi(argv[2]);
    int dst_x = 0;
    int dst_y = 0;
    int64_t *input = new int64_t;
    long long unsigned int timeNow = 1;
    // InterChiplet::receiveMessage(src_x, src_y, dst_x, dst_y, input, sizeof(int64_t));
    std::string fileName = InterChiplet::receiveSync(dst_x, dst_y, src_x, src_y);
    global_pipe_comm.read_data(fileName.c_str(), input, sizeof(int64_t));
    long long int time_end = InterChiplet::readSync(timeNow, dst_x, dst_y, src_x, src_y, sizeof(int64_t), 0);

    long long unsigned int true_time = 5000000;
    timeNow = true_time + time_end; 

    std::vector<std::vector<double>> x_train, x_test;
    std::vector<std::vector<double>> y_train, y_test;
    if (!readDataFromJSON("../temp_data.json", x_train, x_test, y_train, y_test)) {
        std::cout << "数据读取错误" << std::endl;
    }
    
    int size = 2848;
    std::cout<<"size:"<<size<<std::endl;
    double *output = new double[size];

    // InterChiplet::sendMessage(dst_x, dst_y, src_x, src_y, output, size * sizeof(double));
    fileName = InterChiplet::sendSync(src_x, src_y, dst_x, dst_y);
    global_pipe_comm.write_data(fileName.c_str(), output, size * sizeof(double));
    time_end = InterChiplet::writeSync(timeNow, src_x, src_y, dst_x, dst_y, size * sizeof(double), 0);
}