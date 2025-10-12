#pragma once

#include <cstdint>
#include <string>

using std::string;

/**
 * Represents a rational number using decimal floating point.
 *
 * The mantissa has 32 bits, and can represent up to 8 digits.
 * The exponent has 16 bits, and can represent up to 10^65535
 */
class Number {
public:
  static const int MAX_DIGITS = 8;
  static const int MAX_MANTISSA = 99999999;
  static const int MIN_NONZERO_MANTISSA = 10000000;

  int32_t mantissa{0};
  int16_t exponent{0};

  Number() {}
  Number(string s);

  string toString();

  bool operator==(Number const &rhs);
  bool operator!=(Number const &rhs);
  bool operator<(Number const &rhs);
  bool operator<=(Number const &rhs);
  bool operator>(Number const &rhs);
  bool operator>=(Number const &rhs);

  Number operator+(Number rhs);
  Number operator-(Number rhs);
  Number operator*(Number rhs);

  Number operator-();
};
