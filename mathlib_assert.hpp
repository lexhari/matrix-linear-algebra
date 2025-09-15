#ifndef MATHLIB_ASSERT_HPP_INCLUDE
#define MATHLIB_ASSERT_HPP_INCLUDE

#ifdef MATHLIB_DEBUG
    #include <cassert>
#else
    #define NDEBUG
    #include <cassert>
#endif

#endif
