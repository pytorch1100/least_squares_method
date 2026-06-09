#include <iostream>
#include <vector>
#include <Eigen/Dense>

// line : y = a * x + b

int main(int argc, char* argv[])  
{
    std::vector<std::vector<double>> obs_vec = {
        {1.0, 2.0},
        {-1.0, 1.0},
        {1.0, 3.0}
    };
    Eigen::Matrix<double, 3, 2> A = Eigen::Matrix<double, 3, 2>::Zero();
    A << 1, 1, -1, 1, 1, 1;
    std::cout << A << std::endl;

    Eigen::Vector3d b(2, 1, 3);

    Eigen::Vector2d x = (A.transpose() * A ).inverse() * A.transpose() * b;
    std::cout << x << std::endl;
    return 0;
}