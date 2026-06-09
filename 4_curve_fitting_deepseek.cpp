#include <iostream>
#include <vector>
#include <cmath>
#include <Eigen/Dense>

int main() {
    // 修正后的数据（无冲突，高斯形状）
    std::vector<std::vector<double>> obs_vec = {
        {1.0, 2.0}, {2.0, 5.0}, {2.0, 7.0}, {3.0, 5.0}, {4.0, 1.0}
    };

    int m = obs_vec.size();
    Eigen::MatrixXd J(m, 3);
    Eigen::VectorXd f(m);

    // 合理的初始估计
    double c1 = 1.0;   // 峰值
    double c2 = 0.5;   // 宽度系数
    double c3 = 1.0;   // 中心位置

    const int max_iter = 50;
    const double tol = 1e-8;

    for (int iter = 0; iter < max_iter; ++iter) {
        // 计算雅可比矩阵和残差
        for (int i = 0; i < m; ++i) {
            double x = obs_vec[i][0];
            double y = obs_vec[i][1];
            double diff = x - c3;
            double exp_term = std::exp(-c2 * diff * diff);

            J(i, 0) = exp_term;                              // df/dc1
            J(i, 1) = -c1 * diff * diff * exp_term;         // df/dc2
            J(i, 2) = 2 * c1 * c2 * diff * exp_term;        // df/dc3
            f(i) = c1 * exp_term - y;
        }

        // 求解 J * delta = -f  (最小二乘意义)
        Eigen::JacobiSVD<Eigen::MatrixXd> svd(J, Eigen::ComputeThinU | Eigen::ComputeThinV);
        Eigen::Vector3d delta = svd.solve(-f);

        c1 += delta(0);
        c2 += delta(1);
        c3 += delta(2);

        // 收敛判断
        if (delta.norm() < tol) {
            std::cout << "Converged after " << iter + 1 << " iterations.\n";
            break;
        }
    }

    std::cout << "Fitted parameters:\n";
    std::cout << "c1 = " << c1 << "\n";
    std::cout << "c2 = " << c2 << "\n";
    std::cout << "c3 = " << c3 << std::endl;

    return 0;
}