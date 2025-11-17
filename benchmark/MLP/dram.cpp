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
#include "sim_api.h"
using json = nlohmann::json;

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

    // for (const auto& row : data["x_train"]) {
    //     std::vector<double> row_vec;
    //     for (const auto& val : row) {
    //         row_vec.push_back(val);
    //         std::cout << val << " ";
    //     }
    //     std::cout << std::endl;
    //     x_train.push_back(row_vec);
    // }

    // for (const auto& row : data["x_test"]) {
    //     std::vector<double> row_vec;
    //     for (const auto& val : row) {
    //         row_vec.push_back(val);
    //         std::cout << val << " ";
    //     }
    //     std::cout << std::endl;
    //     x_test.push_back(row_vec);
    // }

    // // Extract target data
    // for (const auto& val : data["y_train"]) {
    //     std::vector<double> temp;
    //     if (val == 1) {
    //         temp.push_back(1);
    //         temp.push_back(0);
    //         temp.push_back(0);
    //     } else if (val == 2) {
    //         temp.push_back(0);
    //         temp.push_back(1);
    //         temp.push_back(0);
    //     } else {
    //         temp.push_back(0);
    //         temp.push_back(0);
    //         temp.push_back(1);
    //     }
    //     y_train.push_back(temp);
    //     std::cout << val << " ";
    // }
    // std::cout << std::endl;
    // for (const auto& val : data["y_test"]) {
    //     std::vector<double> temp;
    //     if (val == 1) {
    //         temp.push_back(1);
    //         temp.push_back(0);
    //         temp.push_back(0);
    //     } else if (val == 2) {
    //         temp.push_back(0);
    //         temp.push_back(1);
    //         temp.push_back(0);
    //     } else {
    //         temp.push_back(0);
    //         temp.push_back(0);
    //         temp.push_back(1);
    //     }
    //     y_test.push_back(temp);
    //     std::cout << val << " ";
    // }
    return true;
}

int main(int argc, char** argv) {
    int src_x = atoi(argv[1]);
    int src_y = atoi(argv[2]);
    int dst_x = 0;
    int dst_y = 0;
    int64_t *input = new int64_t;
    InterChiplet::receiveMessage(src_x, src_y, dst_x, dst_y, input, sizeof(int64_t));

    std::vector<std::vector<double>> x_train, x_test;
    std::vector<std::vector<double>> y_train, y_test;
    if (!readDataFromJSON("../temp_data.json", x_train, x_test, y_train, y_test)) {
        std::cout << "数据读取错误" << std::endl;
    }
    
    int size = 2848;
    std::cout<<"size:"<<size<<std::endl;
    double *output = new double[size];
    // for(int i = 0; i < x_train.size(); i++){
    //     for(int j = 0; j < x_train[i].size(); j++){
    //         output[i*x_train[i].size()+j] = x_train[i][j];
    //     }
    // }
    // for(int i = 0; i < x_test.size(); i++){
    //     for(int j = 0; j < x_test[i].size(); j++){
    //         output[i*x_test[i].size()+j+x_train.size()*x_train[0].size()] = x_test[i][j];
    //     }
    // }
    // for(int i = 0; i < y_train.size(); i++){
    //     for(int j = 0; j < y_train[i].size(); j++){
    //         output[i*y_train[i].size()+j+x_train.size()*x_train[0].size()+x_test.size()*x_test[0].size()] = y_train[i][j];
    //     }
    // }
    // for(int i = 0; i < y_test.size(); i++){
    //     for(int j = 0; j < y_test[i].size(); j++){
    //         output[i*y_test[i].size()+j+x_train.size()*x_train[0].size()+x_test.size()*x_test[0].size()+y_train.size()*y_train[0].size()] = y_test[i][j];
    //     }
    // }

    InterChiplet::sendMessage(dst_x, dst_y, src_x, src_y, output, size * sizeof(double));
}