#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include "sim_api.h"
#include "apis_c.h"

// 4D 张量类（用于卷积层）
class Tensor4D {
public:
    std::vector<std::vector<std::vector<std::vector<double>>>> data;
    int n, c, h, w; // batch, channels, height, width
    
    Tensor4D(int n, int c, int h, int w) : n(n), c(c), h(h), w(w) {
        data.resize(n, std::vector<std::vector<std::vector<double>>>(
            c, std::vector<std::vector<double>>(h, std::vector<double>(w, 0.0))));
    }
    
    double& operator()(int ni, int ci, int hi, int wi) {
        return data[ni][ci][hi][wi];
    }
    
    const double& operator()(int ni, int ci, int hi, int wi) const {
        return data[ni][ci][hi][wi];
    }
    
    void randomize(double mean = 0.0, double stddev = 0.1) {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<> d(mean, stddev);
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < c; j++) {
                for (int k = 0; k < h; k++) {
                    for (int l = 0; l < w; l++) {
                        data[i][j][k][l] = d(gen);
                    }
                }
            }
        }
    }
};

// 激活函数
class ActivationFunction {
public:
    static double relu(double x) {
        return std::max(0.0, x);
    }
    
    static std::vector<double> softmax(const std::vector<double>& x) {
        std::vector<double> result(x.size());
        double max_val = *std::max_element(x.begin(), x.end());
        double sum = 0.0;
        
        for (size_t i = 0; i < x.size(); i++) {
            result[i] = std::exp(x[i] - max_val);
            sum += result[i];
        }
        
        for (size_t i = 0; i < x.size(); i++) {
            result[i] /= sum;
        }
        
        return result;
    }
};

// 卷积层（仅推理）
class Conv2D {
public:
    int in_channels, out_channels, kernel_size, stride, padding;
    Tensor4D weights;
    std::vector<double> bias;
    
    Conv2D(int in_ch, int out_ch, int k_size, int str = 1, int pad = 0) 
        : in_channels(in_ch), out_channels(out_ch), kernel_size(k_size), 
          stride(str), padding(pad), weights(out_ch, in_ch, k_size, k_size),
          bias(out_ch, 0.0) {
        // 随机初始化权重（模拟预训练的权重）
        weights.randomize(0.0, std::sqrt(2.0 / (in_ch * k_size * k_size)));
        
        // 随机初始化偏置
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<> d(0.0, 0.1);
        for (int i = 0; i < out_ch; i++) {
            bias[i] = d(gen);
        }
    }
    
    Tensor4D forward(const Tensor4D& input) {
        int batch_size = input.n;
        int input_h = input.h;
        int input_w = input.w;
        
        int output_h = (input_h + 2 * padding - kernel_size) / stride + 1;
        int output_w = (input_w + 2 * padding - kernel_size) / stride + 1;
        
        Tensor4D output(batch_size, out_channels, output_h, output_w);
        
        for (int b = 0; b < batch_size; b++) {
            for (int oc = 0; oc < out_channels; oc++) {
                for (int oh = 0; oh < output_h; oh++) {
                    for (int ow = 0; ow < output_w; ow++) {
                        double sum = bias[oc];
                        
                        for (int ic = 0; ic < in_channels; ic++) {
                            for (int kh = 0; kh < kernel_size; kh++) {
                                for (int kw = 0; kw < kernel_size; kw++) {
                                    int ih = oh * stride - padding + kh;
                                    int iw = ow * stride - padding + kw;
                                    
                                    if (ih >= 0 && ih < input_h && iw >= 0 && iw < input_w) {
                                        sum += input(b, ic, ih, iw) * weights(oc, ic, kh, kw);
                                    }
                                }
                            }
                        }
                        
                        output(b, oc, oh, ow) = ActivationFunction::relu(sum);
                    }
                }
            }
        }
        
        return output;
    }
};

// 最大池化层（仅推理）
class MaxPool2D {
public:
    int kernel_size, stride;
    
    MaxPool2D(int k_size, int str = -1) : kernel_size(k_size) {
        stride = (str == -1) ? k_size : str;
    }
    
    Tensor4D forward(const Tensor4D& input) {
        int batch_size = input.n;
        int channels = input.c;
        int input_h = input.h;
        int input_w = input.w;
        
        int output_h = (input_h - kernel_size) / stride + 1;
        int output_w = (input_w - kernel_size) / stride + 1;
        
        Tensor4D output(batch_size, channels, output_h, output_w);
        
        for (int b = 0; b < batch_size; b++) {
            for (int c = 0; c < channels; c++) {
                for (int oh = 0; oh < output_h; oh++) {
                    for (int ow = 0; ow < output_w; ow++) {
                        double max_val = -std::numeric_limits<double>::infinity();
                        
                        for (int kh = 0; kh < kernel_size; kh++) {
                            for (int kw = 0; kw < kernel_size; kw++) {
                                int ih = oh * stride + kh;
                                int iw = ow * stride + kw;
                                
                                if (ih < input_h && iw < input_w) {
                                    max_val = std::max(max_val, input(b, c, ih, iw));
                                }
                            }
                        }
                        
                        output(b, c, oh, ow) = max_val;
                    }
                }
            }
        }
        
        return output;
    }
};

// 全连接层（仅推理）
class Linear {
public:
    std::vector<std::vector<double>> weights;
    std::vector<double> bias;
    int input_size, output_size;
    
    Linear(int in_size, int out_size) 
        : weights(out_size, std::vector<double>(in_size)),
          bias(out_size, 0.0),
          input_size(in_size), output_size(out_size) {
        
        // 随机初始化权重（模拟预训练的权重）
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<> d(0.0, std::sqrt(2.0 / in_size));
        
        for (int i = 0; i < output_size; i++) {
            bias[i] = d(gen);
            for (int j = 0; j < input_size; j++) {
                weights[i][j] = d(gen);
            }
        }
    }
    
    std::vector<double> forward(const std::vector<double>& input) {
        std::vector<double> output(output_size, 0.0);
        
        for (int i = 0; i < output_size; i++) {
            output[i] = bias[i];
            for (int j = 0; j < input_size; j++) {
                output[i] += weights[i][j] * input[j];
            }
        }
        
        return output;
    }
};

// 简单CNN推理模型
class SimpleCNNInference {
public:
    Conv2D conv1;
    MaxPool2D pool1;
    Conv2D conv2;
    MaxPool2D pool2;
    Linear fc1;
    Linear fc2;
    
    SimpleCNNInference() : conv1(1, 32, 3, 1, 1),  // 输入1通道，输出32通道，3x3卷积核，padding=1
                          pool1(2, 2),             // 2x2最大池化
                          conv2(32, 64, 3, 1, 1),  // 输入32通道，输出64通道
                          pool2(2, 2),             // 2x2最大池化
                          fc1(64 * 7 * 7, 128),    // 展平后全连接
                          fc2(128, 10) {}          // 输出10个类别
    
    std::vector<double> predict(const Tensor4D& input) {
        std::cout << "输入尺寸: [" << input.n << ", " << input.c << ", " << input.h << ", " << input.w << "]" << std::endl;
        
        // 第一个卷积块
        auto conv1_out = conv1.forward(input);
        std::cout << "Conv1输出尺寸: [" << conv1_out.n << ", " << conv1_out.c << ", " << conv1_out.h << ", " << conv1_out.w << "]" << std::endl;
        
        auto pool1_out = pool1.forward(conv1_out);
        std::cout << "Pool1输出尺寸: [" << pool1_out.n << ", " << pool1_out.c << ", " << pool1_out.h << ", " << pool1_out.w << "]" << std::endl;
        
        // 第二个卷积块
        auto conv2_out = conv2.forward(pool1_out);
        std::cout << "Conv2输出尺寸: [" << conv2_out.n << ", " << conv2_out.c << ", " << conv2_out.h << ", " << conv2_out.w << "]" << std::endl;
        
        auto pool2_out = pool2.forward(conv2_out);
        std::cout << "Pool2输出尺寸: [" << pool2_out.n << ", " << pool2_out.c << ", " << pool2_out.h << ", " << pool2_out.w << "]" << std::endl;
        
        // 展平
        std::vector<double> flattened;
        for (int c = 0; c < pool2_out.c; c++) {
            for (int h = 0; h < pool2_out.h; h++) {
                for (int w = 0; w < pool2_out.w; w++) {
                    flattened.push_back(pool2_out(0, c, h, w));
                }
            }
        }
        std::cout << "展平后尺寸: " << flattened.size() << std::endl;
        
        // 第一个全连接层 + ReLU
        auto fc1_out = fc1.forward(flattened);
        for (double& val : fc1_out) {
            val = ActivationFunction::relu(val);
        }
        std::cout << "FC1输出尺寸: " << fc1_out.size() << std::endl;
        
        // 第二个全连接层（输出层）
        auto fc2_out = fc2.forward(fc1_out);
        std::cout << "FC2输出尺寸: " << fc2_out.size() << std::endl;
        
        return fc2_out;
    }
    
    int predict_class(const Tensor4D& input) {
        auto logits = predict(input);
        auto probs = ActivationFunction::softmax(logits);
        
        // 找到概率最大的类别
        int predicted_class = std::max_element(probs.begin(), probs.end()) - probs.begin();
        
        std::cout << "\n预测概率分布:" << std::endl;
        for (int i = 0; i < 10; i++) {
            std::cout << "类别 " << i << ": " << std::fixed << std::setprecision(4) << probs[i];
            if (i == predicted_class) {
                std::cout << " <- 预测类别";
            }
            std::cout << std::endl;
        }
        
        return predicted_class;
    }
};

// 随机数据生成器
class DataGenerator {
public:
    static Tensor4D generateRandomImage() {
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<> dis(0.0, 1.0);
        
        Tensor4D image(1, 1, 28, 28);  // 单张28x28的灰度图像
        
        for (int h = 0; h < 28; h++) {
            for (int w = 0; w < 28; w++) {
                // 生成随机像素值并归一化到[-1, 1]
                image(0, 0, h, w) = dis(gen) * 2.0 - 1.0;
            }
        }
        
        return image;
    }
    
    static void printImage(const Tensor4D& image, int scale = 4) {
        std::cout << "输入图像预览 (缩放显示):" << std::endl;
        for (int h = 0; h < 28; h += scale) {
            for (int w = 0; w < 28; w += scale) {
                double pixel = image(0, 0, h, w);
                // 将像素值映射到字符
                if (pixel > 0.5) std::cout << "██";
                else if (pixel > 0.0) std::cout << "▓▓";
                else if (pixel > -0.5) std::cout << "░░";
                else std::cout << "  ";
            }
            std::cout << std::endl;
        }
        std::cout << std::endl;
    }
};

int main(int argc, char** argv) {
    int idX = atoi(argv[1]);
    int idY = atoi(argv[2]);
    std::cout << "=== 纯C++ CNN推理演示 ===" << std::endl;
    std::cout << "模型架构: Conv2D(1->32) -> MaxPool -> Conv2D(32->64) -> MaxPool -> FC(3136->128) -> FC(128->10)" << std::endl;
    std::cout << std::endl;
    
    // 创建推理模型
    SimpleCNNInference model;
    
    // 生成随机测试图像
    auto test_image = DataGenerator::generateRandomImage();
    int64_t size_A = 1;
    int size = 28*28;
    double *test_image_data = new double[size];
    InterChiplet::sendMessage(0, 1, idX, idY, &size_A, sizeof(int64_t));
    InterChiplet::receiveMessage(idX, idY, 0, 1,  test_image_data, size*sizeof(double));

    // 显示输入图像
    // DataGenerator::printImage(test_image);
    
    std::cout << "=== 开始推理 ===" << std::endl;
    
    // 执行推理
    int predicted_class = model.predict_class(test_image);
    
    std::cout << "\n=== 推理结果 ===" << std::endl;
    std::cout << "预测类别: " << predicted_class << std::endl;
    
    // // 多次推理测试
    // std::cout << "\n=== 批量推理测试 ===" << std::endl;
    // std::vector<int> class_counts(10, 0);
    // int num_tests = 10;
    
    // for (int i = 0; i < num_tests; i++) {
    //     auto random_image = DataGenerator::generateRandomImage();
    //     int pred_class = model.predict_class(random_image);
    //     class_counts[pred_class]++;
    // }
    
    return 0;
}