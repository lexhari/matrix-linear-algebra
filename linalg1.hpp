#ifndef LINALG_HPP_INCLUDE
#define LINALG_HPP_INCLUDE

#include <iostream>
#include "range1.hpp"
#include "vector.hpp"
#include "matrix.hpp"

namespace mathlib
{
    namespace linalg
    {

    // // Canonical unit vector, with entry 1 in the jth position and 0 elsewhere.
    // template<typename T>
    // class canonical
    // {
    //     ...
    // };

    // Vector or matrix entries equal to 1.
    template<typename T>
    class ones
    {
        public:
            Vector<T> operator()(size_t n) const
            {
                return Vector<double>().ones(n);
            }

            Matrix<T> operator()(size_t n, size_t m)
            {
                return Matrix<T>().ones(n,m);
            }
    };

    // Diagonal matrix.
    template<typename T>
    class diagonal
    {
        public:
            template<typename VectorType>
            Matrix<T> operator()(const VectorType &v) const
            {
                size_t n = v.size();
                Matrix<T> diag(n,n);
                for (size_t k=0; k < n; k++)
                    diag(k, k) = (T) v[k];
                return diag;
            }
    };

    // Indentity matrix.
    template<typename T>
    class identity
    {
        public:
            // Overload operator() to return an identity matrix of size n x n.
            Matrix<T> operator()(size_t n) const
            {
                Matrix<T> I(n, n);
                for (size_t k = 0; k < n; k++)
                {
                     I(k, k) = 1;
                }
                return I;
            }
    };

    // // Construct a vector of size n that partitions the interval [a, b] into
    // // n equally spaced subintervals.
    // Vector<double> linspace(double a, double b, size_t n)
    // {
    //     ...
    // }

    // // Construct random vector of size n with entries in the interval [0, 1].
    // Vector<double> vec_randn(size_t n)
    // {
    //     ...
    // }

    // // Construct random vector of size n with entries in the interval [a, b].
    // Vector<double> vec_randn(double a, double b, size_t n)
    // {
    //     ...
    // }

    // // Construct random vector of size n with entries in {1, 2, ..., m}.
    // Vector<long> vec_randn(long m, size_t n)
    // {
    //     ...
    // }

    // // Construct random matrix of shape (n, m) with entries in the interval [0, 1].
    // Matrix<double> mat_randn(size_t n, size_t m)
    // {
    //     ...
    // }

    // // Construct random matrix of shape (n, m) with entries in the interval [a, b].
    // Matrix<double> mat_randn(double a, double b, size_t n, size_t m) {
    //     assert(a <= b);

    //     ...
    // }

    // // Construct random matrix of shape (n, m) with entries in {1, 2, ..., m}.
    // Matrix<long> mat_randn(long M, size_t n, size_t m) {

    //     ...
    // }

    // // Reshape std::vector into class Matrix.
    // template<typename T>
    // Matrix<T> reshape(const std::vector<T> &vec, size_t n, size_t m)
    // {
    //     ...
    // }

    // // Reshape class Vector into class Matrix.
    // template<typename T>
    // Matrix<T> reshape(const Vector<T> &Vec, size_t n, size_t m)
    // {
    //     ...
    // }

    // // Returns the outer product of two std::vectors.
    // template<typename T, typename S>
    // Matrix<T> outer(const std::vector<T> &vec1, const std::vector<S> &vec2)
    // {
    //     ...

    // // Returns the outer product of two class Vectors.
    // template<typename T, typename S>
    // Matrix<T> outer(const Vector<T> &Vec1, const Vector<S> &Vec2)
    // {
    //     ...
    // }

    // // Matrix product.
    // template<typename T, typename S>
    // Matrix<T> dot(const Matrix<T> &M1, const Matrix<S> &M2)
    // {
    //     ...
    // }

    // // Returns boolean that checks if a matrix is square.
    // template<typename T>
    // bool is_square(const Matrix<T> &A)
    // {
    //     ...
    // }

    // // Check compatibility for matrix-vector product.
    // template<typename T>
    // bool is_compatible(const Matrix<T> &A, const Vector<T> &x)
    // {
    //     ...
    // }

    // // Symmetry test.
    // template<typename T>
    // bool is_symmetric(const Matrix<T> &A)
    // {
    //    ...
    // }

    // // Lower triangular test.
    // template<typename T>
    // bool is_tril(const Matrix<T> &A)
    // {
    //    ...
    // }

    // // Upper triangular test.
    // template<typename T>
    // bool is_triu(const Matrix<T> &A)
    // {
    //    ...
    // }

    // // Returns a lower triangular part of a matrix.
    // template<typename T>
    // Matrix<T> tril(const Matrix<T> &A)
    // {
    //    ...
    // }

    // // Returns a upper triangular part of a matrix.
    // template<typename T>
    // Matrix<T> triu(const Matrix<T> &A)
    // {
    //    ...
    // }


}}  // End of namespace mathlib::linalg block

#endif
