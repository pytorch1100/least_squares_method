#include <iostream>
#include <vector>
#include <algorithm>
#include <math.h>
#include <Eigen/Dense>

// curve fitting y = c1 * exp^(c2 * t)
// compute javobian and error
// 1 f(x) = c1 * exp^(c2 * t_i) - y_i


int main(int argc, char* argv[])
{
    std::vector<std::vector<double>> obs_vec = {
        {1950, 53.05e6},
        {1955, 73.04e6},
        {1960, 98.31e6},
        {1965, 139.78e6},
        {1970, 193.48e6},
        {1975, 260.20e6},
        {1980, 320.39e6},
    };

    Eigen::Vector2d delta_c = Eigen::Vector2d::Zero();
    double c1 = 50.0, c2 = 0.5;
    // constexpr int size = obs_vec.size();
    Eigen::VectorXd f_x(7);
    std::cout << f_x.transpose() << std::endl;

    Eigen::Matrix<double, 7, 2> J = Eigen::Matrix<double, 7, 2>::Zero();
    std::cout << J <<std::endl;

    double x_i = 0.0, y_i = 0.0; // init value

    for (int iter = 0; iter < 20; ++iter)
    {
        if (1)
        {
            for (int i = 0; i < obs_vec.size(); ++i)
            {
                x_i = obs_vec[i][0];
                y_i = obs_vec[i][1];
                J.block<1, 2>(i, 0) = Eigen::Matrix<double, 1, 2>(std::exp(c2 * x_i), c1 * x_i * std::exp(c2 * x_i));
                f_x(i) = c1 * std::exp(c2 * x_i) - y_i;
            }

            std::cout << J << std::endl;

            Eigen::MatrixXd H = J.transpose() * J;
            Eigen::VectorXd b = -J.transpose() * f_x;

            Eigen::JacobiSVD<Eigen::MatrixXd> svd(H, Eigen::ComputeThinU | Eigen::ComputeThinV);

            delta_c = svd.solve(b);
            c1 += delta_c(0);
            c2 += delta_c(1);
            std::cout << c1 << "   " << c2 << std::endl;
        }
    }

    return 0;
}