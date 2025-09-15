#ifndef RANGE_HPP_INCLUDE
#define RANGE_HPP_INCLUDE

#include <iostream>
#include <string>
#include <cmath>
#include "mathlib_assert.hpp"
#include "matrix.hpp"

namespace mathlib
{
    // Forward declaration of mathlib::range class.
    class range;
    std::ostream& operator<<(std::ostream &, const range &);
}

/*
 * Object for the integers on the interval [begin, end) if begin > end or
 * (end, begin] otherwise, with elements having uniform distance |step|.
 */
class mathlib::range
{
private:
    long    begin_;             // starting point
    long    end_;               // ending point
    long    step_;              // distance
    size_t  size_;              // number of elements

    // Check if input parameters are correct.
    bool is_valid()
    {
        bool test1 = (begin_ < end_) && (step_ > 0);
        bool test2 = (begin_ > end_) && (step_ < 0);
        return test1 || test2;
    }

    // Calculate the number of elements.
    void compute_size()
    {
        if (is_valid()) {
            size_t distance = static_cast<size_t>(std::abs(end_ - begin_));
            size_ = distance / static_cast<size_t>(std::abs(step_));
            if (static_cast<size_t>(std::abs(step_)) * size_ < distance)
                size_++;
        } else
            size_ = 0;
    }

    bool is_valid_index(size_t k) const
    {
        return (k < size_);
    }

public:
    // Constructor corresponding to [a, b) if a > b or (b, a] otherwise.
    range(long a, long b, long c)
    {
        begin_ = a;
        end_ = b;
        step_ = c;
        compute_size();
    }

    // Shorthand for range(a, b, 1).
    range(long a, long b)
    {
        begin_ = a;
        end_ = b;
        step_ = 1;
        compute_size();
    }

    // Shorthand for range(0, b, 1).
    range(long b)
    {
        begin_ = 0;
        end_ = b;
        step_ = 1;
        compute_size();
    }

    // Subscript operator.
    long operator[](size_t k) const
    {
        assert(is_valid_index(k));
        return begin_ + static_cast<long>(k) * step_;
    }

    // Returns size of range.
    size_t size() const
    {
        return size_;
    }

    // Returns string representation.
    std::string str_repr() const
    {
        return "range(" + std::to_string(begin_) + ", " + std::to_string(end_)
            + ", " + std::to_string(step_) + ")";
    }

    // Returns object output stream.
    friend std::ostream& operator<<(std::ostream &, const range &);

    // Default destructor.
    ~range() {};

};  // End of mathlib::range class declaration.

std::ostream& mathlib::operator<<(
    std::ostream &output, const mathlib::range &rangeObj)
{
    output << "(";
    size_t size = rangeObj.size();
    for (size_t k = 0; k < size; k++) {
        output << rangeObj[k];
        if (k < size - 1)
            output << ", ";
    }
    output << ")";
    return output;
}

#endif
