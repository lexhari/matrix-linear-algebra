#define MATHLIB_DEBUG
#include <iostream>
#include <ostream>
#include <istream>
#include "matrix.hpp"
#include "linalg1.hpp"
#include "range1.hpp"

int main() {

    mathlib::Matrix<double> N;
    std::cout << N.shape() << std::endl; 
    mathlib::Matrix<double> Z(2, 3); std::cout << Z << std::endl;
    mathlib::Matrix<double> A(mathlib::Vector<double>{2,4,6,8}, 2, 2);
    std::cout << A << std::endl << std::endl;
    A.savetxt("matrix.txt");
    mathlib::Matrix<double> Acopy("matrix.txt");
    std::cout << Acopy << std::endl;
    mathlib::Matrix<double> B({1, 2, 3, 4, 6, 5}, 2, 3);
    std::cout << B << std::endl;
    mathlib::Matrix<double> C({ {2, 3, 4}, {5, 6, 7} });
    std::cout << C << std::endl << std::endl;   


    C.assign(0, 0, 0);
    std::cout << C << std::endl << std::endl;
    C.assign_entry(mathlib::range(2), mathlib::range(2), A);
    std::cout << C << std::endl << std::endl;
    C(0, 0) = 0;
    std::cout << C << std::endl << std::endl;

    std::cout << B.col(1) << std::endl; //ito kailangan
    std::cout << B.row(1) << std::endl; //ito kailangan
    std::cout << A.diag() << std::endl; //ito kailangan
    

    mathlib::Matrix<double> I = mathlib::linalg::identity<double>()(5); //ito kailangan
    std::cout << I << std::endl;

    mathlib::Matrix<double> O = mathlib::linalg::ones<double>()(3, 5); //ito kailangan
    std::cout << O << std::endl;

    // check diagonal
    mathlib::Matrix<double> D = mathlib::linalg::diagonal<double>()(mathlib::Vector<double>{2,4,6});
    std::cout << D << std::endl;


    std::cout << B.norm(3) << std::endl;
    std::cout << B.norm_inf() << std::endl;

    std::cout << A.det() << std::endl; //ito kailangan
    std::cout << A.abs() << std::endl; // ito kailangan
    std::cout << B.transpose() << std::endl;

    return 0;
}
