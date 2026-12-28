/*
 * Workshop 1
 * Computer Graphics course
 * Dept of Computing Science, Umea University
 * Niclas Borlin, niclas.borlin@cs.umu.se
 *
 * Adapted from code by Stefan Johansson, stefanj@cs.umu.se
 */

#pragma once

// Common definitions and functions
#include <iostream>
#include <sstream>
#include <iomanip>
#include <string>
#include <glm/vec2.hpp> // for vec2
#include <glm/vec3.hpp> // for vec3
#include <glm/mat4x4.hpp> // for mat4
#include <glm/gtc/type_ptr.hpp> // for glm::value_ptr
#include <glm/gtx/string_cast.hpp> // for glm::to_string

// Macro for index to buffer pointer conversion
#define BUFFER_OFFSET(i) (reinterpret_cast<const char*>(0 + (i)))

// Convert the argument to a string
#define STR(x) #x

// Compute the array size
#define ARRAY_SIZE(x) (sizeof(x)/sizeof(x[0]))

inline float& at(glm::mat4& m, int r, int c)             { return m[c-1][r-1]; }
inline const float& at(const glm::mat4& m, int r, int c) { return m[c-1][r-1]; }

// Convert from decimal to hexadecimal, including the 0x prefix
template< typename T >
std::string int_to_hex( T i )
{
    std::stringstream stream;
    stream << "0x" << std::setfill('0') << std::setw(sizeof(T)*2) 
	   << std::hex << i;
    return stream.str();
}

// *************
// Debug macros

/*
 * Usage:
 * string s = "foo";
 * DEBUG( "Value of s is '" << s << "'");
 * -> DBG: Value of s is 'foo'
 */
#define DEBUG( msg ) \
    std::cerr << "DBG " << __FILE__ << "(" << __LINE__ << "): " << msg << std::endl

/*
 * Usage:
 * string s = "foo";
 * DEBUGVAR( s );
 * -> DBG: testfile.cpp(20) s = foo
 */
#define DEBUGVAR( var )\
    std::cerr << "DBG " << __FILE__ << "(" << __LINE__ << "): " \
    << #var << " = " << (var) << std::endl

// *************
