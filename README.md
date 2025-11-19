# 访存开销占比测试

---
运行典型智能计算模型(包含CNN、Transformer等不少于 5种)的访存延迟占比测试，分析访存延迟在整体计算延迟中的占比情况。

## 环境配置
- 安装LEGOSim仿真器，参考[LEGOSim安装指南](https://github.com/FCAS-LAB/LEGOSIM_MICRO/blob/main/README.md)。
- gcc 版本要最好是7.5.0
- 安装libtorch 2.0.0+cpu
- 下载测试案例benchmark代码，并放置在`LEGOSIM_MICRO/benchmark`目录下。

## 运行测试
- 进入`test_simulator/LEGOSIM_MICRO/benchmark`目录，分别进入各个benchmark子目录，运行对应的`run.sh`脚本即可完成测试并生成访存延迟占比数据。例如：
  ```bash
  cd /benchmark/CNN
  bash run.sh
  ```
- 运行完成后，会在对应目录下生成`memory_access_proportion.txt`文件，记录了DRAM访存延迟在整体计算延迟中的占比情况。