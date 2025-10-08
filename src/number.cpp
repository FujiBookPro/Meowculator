#include "number.h"
#include <cctype>
#include <stdexcept>

Number::Number(string s) {
  bool is_negative = s[0] == '-';
  if (is_negative) {
    s.erase(0, 1);
  }

  bool seen_decimal = false;
  bool seen_msd = false;

  int n_sig_figs = 0;

  for (char digit : s) {
    if (digit == '.') {
      if (seen_decimal) {
        throw std::invalid_argument("More than one decimal in number.");
      } else {
        seen_decimal = true;
        continue;
      }
    }

    if (!std::isdigit(digit)) {
      throw std::invalid_argument("Not a digit.");
    }

    if (!seen_msd && digit != '0') {
      seen_msd = true;
      this->exponent -= 1;
    }

    if (seen_msd) {
      if (n_sig_figs < Number::MAX_DIGITS) {
        this->mantissa *= 10;
        this->mantissa += digit - '0';

        n_sig_figs += 1;
      }

      if (!seen_decimal) {
        this->exponent += 1;
      }
    } else {
      if (seen_decimal) {
        this->exponent -= 1;
      }
    }
  }

  if (this->mantissa == 0) {
    this->exponent = 0;
  } else {
    while (n_sig_figs < Number::MAX_DIGITS) {
      this->mantissa *= 10;
      n_sig_figs += 1;
    }
  }

  this->mantissa *= is_negative ? -1 : 1;
}

bool Number::operator==(Number const &rhs) {
  return this->mantissa == rhs.mantissa && this->exponent == rhs.exponent;
}

bool Number::operator!=(Number const &rhs) { return !(*this == rhs); }

bool Number::operator<(Number const &rhs) {
  if (this->exponent == rhs.exponent) {
    return this->mantissa < rhs.mantissa;
  } else if ((this->mantissa > 0 && rhs.mantissa > 0) ||
             (this->mantissa < 0 && rhs.mantissa < 0)) {
    return this->exponent < rhs.exponent;
  } else {
    return this->mantissa < rhs.mantissa;
  }
}

bool Number::operator<=(Number const &rhs) {
  return *this < rhs || *this == rhs;
}

bool Number::operator>(Number const &rhs) {
  if (this->exponent == rhs.exponent) {
    return this->mantissa > rhs.mantissa;
  } else if ((this->mantissa > 0 && rhs.mantissa > 0) ||
             (this->mantissa < 0 && rhs.mantissa < 0)) {
    return this->exponent > rhs.exponent;
  } else {
    return this->mantissa > rhs.mantissa;
  }
}

bool Number::operator>=(Number const &rhs) {
  return *this > rhs || *this == rhs;
}

string Number::toString() {
  string out = "";
  out += std::to_string(this->mantissa);
  out += "x10^";
  out += std::to_string(this->exponent);

  if (this->mantissa >= 0) {
    out.insert(1, ".");
  } else {
    out.insert(2, ".");
  }
  return out;
}
