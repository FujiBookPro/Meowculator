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

Number Number::operator+(Number rhs) {
  Number sum{};
  sum.mantissa = this->mantissa;
  sum.exponent = this->exponent;

  while (sum.exponent > rhs.exponent && rhs.mantissa != 0) {
    rhs.mantissa /= 10;
    rhs.exponent += 1;
  }

  while (sum.exponent < rhs.exponent && sum.mantissa != 0) {
    sum.mantissa /= 10;
    sum.exponent += 1;
  }

  sum.mantissa += rhs.mantissa;

  if (sum.mantissa > Number::MAX_MANTISSA) {
    sum.mantissa /= 10;
    sum.exponent += 1;
  }

  if (sum.mantissa != 0 &&
      std::abs(sum.mantissa) < Number::MIN_NONZERO_MANTISSA) {
    sum.mantissa *= 10;
    sum.exponent -= 1;
  }

  return sum;
}

Number Number::operator-() {
  Number output{};
  output.mantissa = -this->mantissa;
  output.exponent = this->exponent;
  return output;
}

Number Number::operator-(Number rhs) { return *this + (-rhs); }

Number Number::operator*(Number rhs) {
  Number output{};

  int32_t mantissaA = this->mantissa;
  int32_t mantissaB = rhs.mantissa;

  int digitsRemoved = 0;

  while (digitsRemoved < 7 && mantissaA % 10 == 0) {
    mantissaA /= 10;
    digitsRemoved += 1;
  }

  while (digitsRemoved < 7 && mantissaB % 10 == 0) {
    mantissaB /= 10;
    digitsRemoved += 1;
  }

  while (digitsRemoved < 7) {
    if (mantissaA > mantissaB) {
      mantissaA /= 10;
      digitsRemoved += 1;
    } else if (mantissaA < mantissaB) {
      mantissaB /= 10;
      digitsRemoved += 1;
    } else {
      mantissaA /= 10;
      digitsRemoved += 1;
    }
  }

  output.mantissa = mantissaA * mantissaB;
  output.exponent = this->exponent + rhs.exponent;

  if (output.mantissa == 0) {
    output.exponent = 0;
  } else if (std::abs(output.mantissa) > Number::MAX_MANTISSA) {
    output.mantissa /= 10;
    output.exponent += 1;
  }

  return output;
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
