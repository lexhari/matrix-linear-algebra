// Vector header file
// CARDENAS, Alexis Harriet G.
// CMSC 116 - Q

#ifndef VECTOR_HPP_INCLUDE
#define VECTOR_HPP_INCLUDE

#include <ostream>
#include <fstream>
#include <vector>
#include <initializer_list>
#include <iostream>

namespace mathlib
{
	// Vector class/object
	template <typename T>
	class Vector
	{
		// INITIALIZING
	private:
		size_t size_;		  // Size of vector
		std::vector<T> elem_; // Vctor elements

	public:
		// CONSTRUCTORS

		// Constructs an empty vector with size 0
		Vector()
		{
			elem_ = std::vector<T>();
			size_ = 0;
		}

		// Constructs a vector of size n, filled with zeros
		Vector(size_t n)
		{
			elem_ = std::vector<T>(n, 0);
			size_ = n;
		}

		// Constructs a vector initialized with the values in the initializer list.
		Vector(std::initializer_list<T> &&list_vals)
		{
			elem_ = std::vector<T>(list_vals); // Assign the values from the initial list passed
			size_ = elem_.size();			   // Gets the size of the intialized vector
		}

		// *****************************************************************************

		// GETTERS

		// Returns the size of the vector.
		size_t size() const
		{
			return size_;
		}

		// Returns the vector's elements.
		std::vector<T> get_elem() const
		{
			return elem_;
		}

		// Handles operator overloads
		T operator[](size_t idx) const
		{
			if (idx >= size_)
			{
				throw std::out_of_range("Index out of bounds");
			}
			return elem_[idx];
		}

		static Vector<T> ones(size_t n)
		{
			return Vector<T>(std::vector<T>(n, static_cast<T>(1)));
		}

		// *****************************************************************************

		// LINEAR ALGREBRA OPERATIONS AND FUNCTIONS

		// Prints the elements of the vector.
		void print() const
		{
			std::cout << std::endl
					  << "[";
			for (size_t k = 0; k < size_; k++)
			{
				if (k < size_ - 1)
					std::cout << elem_[k] << ", ";
				else
					std::cout << elem_[k] << "]" << std::endl;
			}
		}

		// Assigns a value to the element at index idx.
		void assign(size_t idx, T value)
		{
			if (idx >= size_)
			{
				throw std::out_of_range("Index out of bounds");
			}
			elem_[idx] = value;
		}

		// Computes the dot product with anoter vector.
		template <typename S>
		double dot(const Vector<S> &V) const
		{
			double value = 0;
			if (size_ != V.size())
			{
				std::cerr << "\nError:  Cannot take the dot of vectors of sizes " << size_ << " and " << V.size() << "." << std::endl;
				return 0;
			}
			else
			{
				for (size_t k = 0; k < size_; k++)
					value += elem_[k] * V[k];
				return value;
			}
		}

		// Checks if two vectors are equal.

		// Initially, the is_equal method only checks if the number of elements of two vectors are equal.
		// However, by definition, equal vectors/matrices also mean that every corresponding element has the same value.
		// Hence, in this implementation, each element is also checked with the other vector.
		template <typename S>
		bool is_equal(const Vector<S> &V) const
		{
			if (size_ != V.size())
				return false;

			for (size_t i = 0; i < size_; ++i)
			{
				if (elem_[i] != V[i])
					return false;
			}

			return true;
		}
	}; //  end of class vector

	// Define the operator<< to print Vector<T> objects
	template <typename T>
	std::ostream &operator<<(std::ostream &out, const Vector<T> &vec)
	{
		out << "[";
		for (size_t i = 0; i < vec.size(); ++i)
		{
			out << vec[i];
			if (i != vec.size() - 1)
			{
				out << ", ";
			}
		}
		out << "]";
		return out;
	}

}

#endif