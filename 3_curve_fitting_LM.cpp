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

    Eigen::Vector3d delta_c = Eigen::Vector3d::Zero();
    double c1 = 1.0, c2 = 1.0, c3 = 1.0;
    Eigen::VectorXd f_x(5);
    std::cout << f_x.transpose() << std::endl;

    Eigen::Matrix<double, 5, 3> J = Eigen::Matrix<double, 5, 3>::Zero();
    std::cout << J <<std::endl;

    double x_i = 0.0, y_i = 0.0; // init value
    double threshold = 1e-8;
    for (int iter = 0; iter < 50; ++iter)
    {

        for (int i = 0; i < obs_vec.size(); ++i)
        {
            x_i = obs_vec[i][0];
            y_i = obs_vec[i][1];

            J(i, 0) = std::exp(-c2 * (x_i - c3) * (x_i - c3));
            J(i, 1) = -c1 * (x_i - c3) * (x_i - c3) * std::exp(-c2 * (x_i - c3) * (x_i - c3));
            J(i, 2) = 2 * c1 * c2 * (x_i - c3) * std::exp(-c2 * (x_i - c3) * (x_i - c3));

            f_x(i) = c1 * std::exp(-c2 * (x_i - c3) * (x_i - c3)) - y_i;
        }

        Eigen::MatrixXd H = J.transpose() * J;
        double lambda = 0.12;
        H.diagonal() *= (1.0 + lambda);
        Eigen::VectorXd b = -J.transpose() * f_x;

        Eigen::JacobiSVD<Eigen::MatrixXd> svd(H, Eigen::ComputeThinU | Eigen::ComputeThinV);

        const auto &singularValues = svd.singularValues();
        double cond = singularValues(0) / singularValues(singularValues.size() - 1);

        std::cout << "Condition number (2-norm): " << cond << std::endl;

        delta_c = svd.solve(b);

        c1 += delta_c(0);
        c2 += delta_c(1);
        c3 += delta_c(2);
        
        if (delta_c.norm() < threshold)
        {
            /* code */
            std::cout << c1 << "   " << c2 << "   " << c3 << std::endl;
            std::cout << "Converged after " << iter + 1 << " iterations.\n";
            break;
        }
    }

    return 0;
}