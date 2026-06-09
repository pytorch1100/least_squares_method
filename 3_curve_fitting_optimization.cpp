#include <iostream>
#include <vector>
#include <algorithm>
#include <math.h>
#include <Eigen/Dense>

// curve fitting y = c1 * exp^(-c2 * (t - c3)^2)
// compute javobian and error
// 1 f(x) = c1 * exp^(c2 * t_i) - y_i


int main(int argc, char* argv[])
{
    std::vector<std::vector<double>> obs_vec = {
        {1, 3},
        {2, 5},
        {2, 7},
        {3, 5},
        {4, 1}
    };

    int m = obs_vec.size();

    // 合理的初始估计
    double c1 = 1.0;   // 峰值
    double c2 = 1;   // 宽度系数
    double c3 = 1.0;   // 中心位置

    Eigen::VectorXd f_x(m);
    std::cout << f_x.transpose() << std::endl;

    
    Eigen::MatrixXd J(m, 3);

    double x_i = 0.0, y_i = 0.0; // init value
    const double tol = 1e-8;

    for (int iter = 0; iter < 20; ++iter)
    {

        for (int i = 0; i < obs_vec.size(); ++i)
        {
            x_i = obs_vec[i][0];
            y_i = obs_vec[i][1];

            double diff = x_i - c3;
            double exp_term = std::exp(-c2 * diff * diff);

            J(i, 0) = exp_term;
            J(i, 1) = -c1 * diff * diff * exp_term;
            J(i, 2) = 2 * c1 * c2 * diff * exp_term;

            f_x(i) = c1 * exp_term - y_i;
        }

        // std::cout << J << std::endl;

        // Eigen::JacobiSVD<Eigen::MatrixXd> svd(H, Eigen::ComputeThinU | Eigen::ComputeThinV);

        // delta_c = svd.solve(b);

        Eigen::JacobiSVD<Eigen::MatrixXd> svd(J, Eigen::ComputeThinU | Eigen::ComputeThinV);
        Eigen::Vector3d delta_c = svd.solve(-f_x);

        c1 += delta_c(0);
        c2 += delta_c(1);
        c3 += delta_c(2);
        if (delta_c.norm() <tol)
        {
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