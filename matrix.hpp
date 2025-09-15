#ifndef MATRIX_HPP_INCLUDE
#define MATRIX_HPP_INCLUDE

#include <cassert>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <iostream>
#include "vector.hpp"

namespace mathlib
{
    /*
     * Matrix class to handle basic linear algebra operations.
     * Elements are stored as a contiguous STL vector.
     */
    template <typename T>
    class Matrix
    {

    private:
        std::vector<T> elem_ = std::vector<T>();
        
    public:
        std::vector<size_t> shape_ = std::vector<size_t>(2);

        // Default constructor.
        Matrix() {}

        // Constructor for zero matrix with shape equal to (num_row, num_col).
        Matrix(size_t n_row, size_t n_col)
        {
            shape_[0] = n_row;
            shape_[1] = n_col;
            elem_ = std::vector<T>(n_row * n_col, 0);
        }

        // Constructor with vector, number of rows and columns as parameters.
        Matrix(const std::vector<T> &v, size_t n_row, size_t n_col)
        {
            if (v.size() != n_row * n_col)
            {
                std::cerr << "\n Error: Cannot construct matrix of shape"
                          << "(" << n_row << "," << n_col << ")"
                          << "for vector of size" << v.size() << "." << std::endl;
            }
            else
            {
                shape_[0] = n_row;
                shape_[1] = n_col;
                elem_ = v;
            }
        }

        Matrix(const Vector<T> &v, size_t n_row, size_t n_col)
        {
            if (v.size() != n_row * n_col)
            {
                std::cerr << "\n Error: Cannot construct matrix of shape"
                          << "(" << n_row << "," << n_col << ")"
                          << "for vector of size" << v.size() << "." << std::endl;
            }
            else
            {
                shape_[0] = n_row;
                shape_[1] = n_col;
                elem_ = v.get_elem();
            }
        }

        // Constructor with txt filename as parameter. Contents of input file should
        // be written in row format and separated a by space.
        Matrix(const std::string &filename)
        {
            std::ifstream file(filename);
            if (!file.is_open())
            {
                std::cerr << "Error: No file " << filename << " found." << std::endl;
            }
            else
            {
                size_t n_row = 0;
                std::string line;
                if (file.is_open())
                {
                    while (getline(file, line))
                    {
                        std::stringstream split(line);
                        T value;
                        while (split >> value)
                            elem_.push_back(value);
                        n_row++;
                    }
                }
                file.close();
                shape_[0] = n_row;
                shape_[1] = static_cast<size_t>(elem_.size()) / n_row;
                if (shape_[0] * shape_[1] != elem_.size())
                {
                    std::cerr << "Error: Data is not rectangular." << std::endl;
                    shape_[0] = 0;
                    shape_[1] = 0;
                    elem_ = std::vector<T>();
                }
            }
        }

        // Constructor with initializer_list, number of rows and columns as parameters.
        Matrix(std::initializer_list<T> &&vals, size_t n_row, size_t n_col) {
            shape_[0] = n_row;
            shape_[1] = n_col;
            elem_ = std::move(vals);

            if (elem_.size() != n_row * n_col) {
                throw std::invalid_argument("Initializer list size does not match matrix dimensions");
            }
        }

        // Constructor with initializer_list of initializer_list as parameter.
        Matrix(std::initializer_list<std::initializer_list<T>> &&v)
        {
            shape_[0] = v.size();
            shape_[1] = v.begin()->size();
            elem_.reserve(shape_[0] * shape_[1]);
            for (const auto &row : v)
            {
                elem_.insert(elem_.end(), row);
            }
        }

        // Returns the shape of the matrix.
        mathlib::Vector<size_t> shape() const
        {
            mathlib::Vector<size_t> shape_vec(2);
            shape_vec.assign(0, shape_[0]);
            shape_vec.assign(1, shape_[1]);
            return shape_vec;
        }

        // // Returns the string representation of the shape
        // std::string str_shape() const
        // {
        //     ...
        // }

        // // Number of rows.
        // size_t nrow() const
        // {
        //    ...
        // }

        // // Number of columns
        // size_t ncol() const
        // {
        //     ...
        // }

        // // Returns the elements of the matrix.
        // std::vector<T> get_elem() const
        // {
        //     ...
        // }

        // // Element Access.
        // T get(size_t k) const
        // {
        //    ...
        // }

        // // Matrix entry access.
        // void entry(size_t k, const T val)
        // {
        //    ...
        // }

        // // ELement assignment.
        // T& set(size_t k)
        // {
        //    ...
        // }

        // Total number of elements.
        size_t size() const
        {
            return shape_[0] * shape_[1];
        }

        // Save matrix elem to a txt file.
        void savetxt(const std::string &filename) const
        {
            std::ofstream file(filename);
            if (file.is_open())
            {
                for (size_t row = 0; row < shape_[0]; row++)
                {
                    for (size_t col = 0; col < shape_[1]; col++)
                    {
                        file << std::scientific << std::setprecision(15) << elem_[row * shape_[1] + col];
                        if (col < shape_[1] - 1)
                        {
                            file << " ";
                        }
                    }
                    file << "\n"; // Move the new line outside the inner loop
                }
                file.close();
            }
            else
            {
                std::cerr << "Error: No File " << filename << " exists." << std::endl;
                return;
            }
        }

        // Assign val as the (i, j) element.
        void entry(size_t i, size_t j, const T val)
        {
            assert((i < shape_[0] && j < shape_[1]));
            elem_[i * shape_[1] + j] = val;
        }

        // Assign val as the (i, j) element.
        void assign(size_t i, size_t j, const T val)
        {
            this->entry(i, j, val);
        }

        // Assign the elements of vector vals with the respective row and column indices
        // in row_inds and col_inds.
        template <typename VectorType1, typename VectorType2, typename S>
        void assign_entry(const VectorType1 &row_idxs,
                          const VectorType2 &col_idxs, const Matrix<S> &vals)
        {
            assert(row_idxs.size() * col_idxs.size() == vals.size());
            for (size_t k = 0; k < row_idxs.size(); k++)
            {
                for (size_t j = 0; j < col_idxs.size(); j++)
                {
                    this->entry(static_cast<size_t>(row_idxs[k]), static_cast<size_t>(col_idxs[j]), T(vals.get_entry(k, j)));
                }
            }
        }

        // // Returns the row of the matrix corresponding to the given index.
        // // Output is of class Vector.
        // Vector<T> operator[](size_t idx) const
        // {
        //     ...
        // }

        // Return the (i, j) element.
        T get_entry(size_t i, size_t j) const
        {
            // Ensure that i and j are within bounds
            assert(i < shape_[0] && j < shape_[1]);

            // Return the value of the element at (i, j)
            return elem_[i * shape_[1] + j];
        }

        // Returns address of (i, j) element.
        T &operator()(size_t i, size_t j)
        {
            return elem_[i * shape_[1] + j];
        }

        // Returns jth column of matrix as a class Vector.
        Vector<T> col(size_t j) const
        {
            assert(j < shape_[1]);
            Vector<T> col_j(shape_[0]);
            for (size_t k = 0; k < shape_[0]; k++)
            {
                col_j.assign(k, elem_[k * shape_[1] + j]);
            }
            return col_j;
        }

        // Returns ith row of matrix as a class Vector.
        Vector<T> row(size_t i) const
        {
            assert(i < shape_[0]);
            Vector<T> row_i(shape_[1]);
            for (size_t k = 0; k < shape_[1]; k++)
            {
                row_i.assign(k, elem_[i * shape_[1] + k]);
            }
            return row_i;
        }

        // Returns the diagonal of a matrix as a class Vector.
        Vector<T> diag() const
        {
            Vector<T> diag_mat(shape_[0]);
            for (size_t k = 0; k < shape_[0]; k++)
            {
                diag_mat.assign(k, (*this).get_entry(k, k));
            }
            return diag_mat;
        }
        /*
            // Return matrix elements as a single class Vector.
            Vector<T> flatten() const
            {
                ...
            }

            // Return maximum of each column of the matrix and the associated indices.
            std::tuple<Vector<size_t>, Vector<T>> argmax_col() const
            {
                ...
            }

            // Return maximum of each column of the matrix.
            Vector<T> max_col() const
            {
               ...
            }

            // Return maximum of each row of the matrix and the associated indices.
            std::tuple<Vector<size_t>, Vector<T>> argmax_row() const
            {
                ...
            }

            // Return maximum of each row of the matrix.
            Vector<T> max_row() const
            {
                ...
            }
            // Return minimum of each column of the matrix and the associated indices.
            std::tuple<Vector<size_t>, Vector<T>> argmin_col() const
            {
               ...
            }

            // Return minimum of each column of the matrix.
            Vector<T> min_col() const
            {
               ...
            }

            // Return minimum of each row of the matrix and the associated indices.
            std::tuple<Vector<size_t>, Vector<T>> argmin_row() const
            {
                ...
            }

            // Return minimum of each row of the matrix.
            Vector<T> min_row() const
            {
                ...
            }

            // Returns the matrix-vector product.
            template<typename S>
            Vector<T> operator*(const Vector<S> &V) const
            {
               ...
            }

            // Append parameter std::vector by column.
            void col_append(const std::vector<T> &vec)
            {
               ...
            }

            // Append parameter class Vector by column.
            void col_append(const Vector<T> &Vec)
            {
                this->col_append(Vec.get_elem());
            }


            // Append parameter matrix by columns.
            void col_append(const Matrix<T> &M)
            {
                ...
            }

            // Remove last row of matrix.
            void pop_back()
            {
                ...
            }
        */
        // Matrix push_back version with std::vector parameter.
        void push_back(const std::vector<T> &vec)
        {
            if (shape_[0] == 0)
            {
                elem_ = vec;
                shape_[0] = 1;
                shape_[1] = vec.size();
            }
            else if (shape_[1] != vec.size())
            {
                std::cerr << "\nError: Cannot push back vector of size "
                          << vec.size() << " into matrix of shape "
                          << this->str_shape() << std::endl;
                return;
            }
            else
            {
                elem_.insert(elem_.end(), vec.begin(), vec.end());
                shape_[0] += 1;
            }
        }

        // Matrix push_back version with class Vector parameter.
        void push_back(const Vector<T> &Vec)
        {
            this.push_back(Vec.get_elem());
        }

        // // Append parameter vector by row.
        // void row_append(const std::vector<T> &vec)
        // {
        //     ...
        // }

        // // Append parameter class Vector by row.
        // void row_append(const Vector<T> &Vec)
        // {
        //    ...
        // }

        // // Append parameter matrix by rows.
        // void row_append(const Matrix<T> &M)
        // {
        //     ...
        // }

        // Construct matrix of shape (num_row, num_col) with all entries equal to 1.
        Matrix<T> ones(size_t n_row, size_t n_col)
        {
            std::vector<T> ones_vector(n_row * n_col, static_cast<T>(1));
            return Matrix<T>{std::move(ones_vector), n_row, n_col};
        }

        // // Returns true if all values of the boolean Matrix are true.
        // bool all() const
        // {
        //     ...
        // }

        // // Returns true if at least one value of the boolean Matrix is true.
        // bool any() const
        // {
        //     ...
        // }

        // // Check if matrix has same shape with other parameter matrix.
        // template<typename S>
        // bool has_same_shape(const Matrix<S>& M) const
        // {
        //     ...
        // }

        // Check if matrix is square.
        bool is_square() const
        {
            return shape_[0] == shape_[1];
        }

        // // Check if two matrices are equal.
        // bool is_equal(const Matrix<T> &M) const
        // {
        //     ...
        // }

        // Returns the Euclidean (Frobenius) norm of the matrix.
        double norm() const
        {
            return this->norm(2.0);
        }

        // Returns the lp-norm of the matrix.
        double norm(double p) const
        {
            assert(p >= 0);
            double length = 0;
            if (p <= 0)
            {
                std::cerr << "\nError: Non-positive power is undefined.\n";
                return 0;
            }
            else
            {
                size_t n = this->size();
                for (size_t k = 0; k < n; k++)
                {
                    length += std::pow(std::abs(elem_[k]), p);
                }
                return std::pow(length, 1.0 / p);
            }
        }

        // Returns the supremum norm of the matrix.
        double norm_inf() const
        {
            double sup_norm = std::abs(elem_[0]);
            size_t n = this->size();
            for (size_t k = 1; k < n; k++)
            {
                if (sup_norm < std::abs(elem_[k]))
                {
                    sup_norm = std::abs(elem_[k]);
                }
            }
            return sup_norm;
        }

        // Returns the dot product with the input parameter matrix.
        // template <typename S>
        // double sdot(const Matrix<S> &M) const {
        //     ...}

        // Returns the determinant of the marix. Calculated via Laplace expansion
        // with respect to first row.
        T det() const
        {
            if (not this->is_square())
            {
                std::cerr << "Error: Input matrix is not square.\n";
                return 0;
            }
            else
            {
                T d = 0;
                size_t n = shape_[0];
                if (n == 0)
                {
                    std::cerr << "Error: Determinant of empty matrix is undefined.\n";
                    return 0;
                }
                else if (n == 1)
                {
                    d = elem_[0];
                }
                else if (n == 2)
                {
                    d = elem_[0] * elem_[3] - elem_[1] * elem_[2];
                }
                else
                {
                    for (size_t k = 0; k < n; k++)
                    {
                        Matrix<T> minor_mat(n - 1, n - 1);
                        size_t m_i = 0;
                        for (size_t i = 0; i < n; i++)
                        {
                            size_t m_j = 0;
                            for (size_t j = 0; j < n; j++)
                            {
                                if (j == k)
                                {
                                    continue;
                                }
                                minor_mat.entry(m_i, m_j, this->get_entry(i, j));
                                m_j++;
                            }
                            m_i++;
                        }
                        d += std::pow(-1, k) * elem_[k] + minor_mat.det();
                    }
                }
                return d;
            }
        }
        /*
            // Returns the maximum element of the matrix and the corresponding index.
            std::tuple<size_t, T> argmax() const
            {
                ...
            }

            // Returns the maximum element of the matrix.
            T max() const
            {
                ...
            }

            // Returns the minimum element of the matrix and the corresponding index.
            std::tuple<size_t, T> argmin() const
            {
                ...
            }

            // Returns the minimum element of the matrix.
            T min() const
            {
                ...
            }
            // Returns the sum of elements of the matrix.
            T sum() const
            {
                ...
            }

            // Returns the trace of a matrix.
            T trace() const
            {
                ...
            }
        */
        // Returns the matrix with elements in absolute values.
        Matrix<T> abs() const
        {
            size_t n = this->size();
            Matrix<T> this_abs(shape_[0], shape_[1]);
            for (size_t k = 0; k < n; k++)
            {
                this_abs.elem_[k] = std::abs(elem_[k]);
            }
            return this_abs;
        }
        /*
            // Matrix componentwise power.
            Matrix<T> pow(double p) const
            {
               ...
            }

            // Matrix product.
            Matrix<T> dot(const Matrix<T> & M) const
            {
                ...
            }

            // Return slices of the matrix with parameters std::vector.
            template<typename RowVectorType, typename ColVectorType>
            Matrix<T> slice(const RowVectorType &row_idxs, const ColVectorType &col_idxs)
                const
            {
                ...
            }
        */
        // Return the transpose of the matrix.
        Matrix<T> transpose() const
        {
            Matrix<T> MT(shape_[1], shape_[0]);
            for (size_t k = 0; k < shape_[0]; k++)
            {
                for (size_t j = 0; j < shape_[1]; j++)
                {
                    MT(j,k) = this->get_entry(k, j);
                }
            }
            return MT;
        }

        /*


            Matrix<T> operator-() const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator+(const Matrix<S> &M) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator+(const S scalar) const
            {
               ...
            }

            template<typename S>
            Matrix<T> operator+=(const Matrix<S> &M)
            {
               ...
            }

            template<typename S>
            Matrix<T> operator+=(const S scalar)
            {
                ...
            }

            template<typename S>
            Matrix<T> operator-(const Matrix<S> &M) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator-(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator-=(const Matrix<S> &M)
            {
                ...
            }

            template<typename S>
            Matrix<T> operator-=(const S scalar)
            {
                ...
            }


            template<typename S>
            Matrix<T> operator*(const Matrix<S> &M) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator*(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator*=(const Matrix<S> &M)
            {
               ...
            }

            template<typename S>
            Matrix<T> operator*=(const S scalar)
            {
                ...
            }

            template<typename S>
            Matrix<T> operator/(const Matrix<S> &M) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator/(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<T> operator/=(const Matrix<S> &M)
            {
               ...
            }

            template<typename S>
            Matrix<T> operator/=(const S scalar)
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator==(const Matrix<S> &that) const
            {
               ...
            }

            template<typename S>
            Matrix<bool> operator==(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator!=(const Matrix<S> &that) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator!=(const S scalar) const
            {
               ...
            }

            template<typename S>
            Matrix<bool> operator>(const Matrix<S> &that) const
            {
               ...
            }

            template<typename S>
            Matrix<bool> operator>(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator>=(const Matrix<S> &that) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator>=(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator<(const Matrix<S> &that) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator<(const S scalar) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator<=(const Matrix<S> &that) const
            {
                ...
            }

            template<typename S>
            Matrix<bool> operator<=(const S scalar) const
            {
                ...
            }
        */
        ~Matrix() {}

    }; // End of mathlib::Matrix class declaration.
    /*
    template<typename T, typename S>
    mathlib::Matrix<T> operator+(const S scalar, const mathlib::Matrix<T> &M)
    {
        ...
    }

    template<typename T, typename S>
    mathlib::Matrix<T> operator-(const S scalar, const mathlib::Matrix<T> &M)
    {
        ...
    }

    template<typename T, typename S>
    mathlib::Matrix<T> operator*(const S scalar, const mathlib::Matrix<T> &M)
    {
        ...
    }

    template<typename T, typename S>
    mathlib::Matrix<T> operator/(const S scalar, const mathlib::Matrix<T> &M)
    {
        ...
    }

    */

    // Returns class Matrix output stream.
    template <typename T>
    std::ostream &operator<<(std::ostream &output, const mathlib::Matrix<T> &MatrixObj)
    {
        for (size_t i = 0; i < MatrixObj.shape_[0]; ++i)
        {
            for (size_t j = 0; j < MatrixObj.shape_[1]; ++j)
            {
                output << MatrixObj.get_entry(i, j) << " ";
            }
            output << std::endl;
        }
        return output;
    }

    // Generic console output of matrix.
    template <typename T>
    void print(const mathlib::Matrix<T> &MatrixObj)
    {
        for (size_t i = 0; i < MatrixObj.shape_[0]; ++i)
        {
            for (size_t j = 0; j < MatrixObj.shape_[1]; ++j)
            {
                std::cout << MatrixObj.get_entry(i, j) << " ";
            }
            std::cout << std::endl;
        }
    }

} // End of mathlib namespace block.

#endif
