# 最小二乘法求解

## 线性最小二乘

直线拟合，有解析解



## 非线性最小二乘

曲线拟合等问题，迭代法求解，如高斯牛顿法，LM法等

有问题

### 3_curve_fitting_GN.cpp

该文件中，使用GN法求解曲线拟合问题，因为$J^TJ$的条件数为1807.24较大，高斯牛顿无法解决这类病态问题。需要使用LM法改进

![image-20260609143329352](/home/iam1100/.config/Typora/typora-user-images/image-20260609143329352.png)

### 3_curve_fitting_LM.cpp

todo 使用LM优化