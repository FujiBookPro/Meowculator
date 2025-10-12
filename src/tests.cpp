#include <catch2/catch_test_macros.hpp>

#include "number.h"

TEST_CASE("Numbers construct correctly", "[Number::Number]") {
  Number a;
  REQUIRE(a.mantissa == 0);
  REQUIRE(a.exponent == 0);

  Number b("100");
  REQUIRE(b.mantissa == 10000000);
  REQUIRE(b.exponent == 2);

  Number c("0.001");
  REQUIRE(c.mantissa == 10000000);
  REQUIRE(c.exponent == -3);

  Number d("-1800");
  REQUIRE(d.mantissa == -18000000);
  REQUIRE(d.exponent == 3);

  Number e("-0.001");
  REQUIRE(e.mantissa == -10000000);
  REQUIRE(e.exponent == -3);

  Number f("28501.017");
  REQUIRE(f.mantissa == 28501017);
  REQUIRE(f.exponent == 4);

  Number g("184000006.000011");
  REQUIRE(g.mantissa == 18400000);
  REQUIRE(g.exponent == 8);

  Number h("0.00000000987234");
  REQUIRE(h.mantissa == 98723400);
  REQUIRE(h.exponent == -9);

  Number i("130000000000000");
  REQUIRE(i.mantissa == 13000000);
  REQUIRE(i.exponent == 14);

  Number j("0.");
  REQUIRE(j.mantissa == 0);
  REQUIRE(j.exponent == 0);

  Number k(".0");
  REQUIRE(k.mantissa == 0);
  REQUIRE(k.exponent == 0);

  Number l(".");
  REQUIRE(l.mantissa == 0);
  REQUIRE(l.exponent == 0);
}

TEST_CASE("Numbers can convert to strings", "[Number::toString]") {
  Number a;
  REQUIRE(a.toString() == "0.x10^0");

  Number b("100");
  REQUIRE(b.toString() == "1.0000000x10^2");

  Number c("-1800");
  REQUIRE(c.toString() == "-1.8000000x10^3");

  Number d("-0.001");
  REQUIRE(d.toString() == "-1.0000000x10^-3");

  Number e("28501.017");
  REQUIRE(e.toString() == "2.8501017x10^4");

  Number f("184000006.000011");
  REQUIRE(f.toString() == "1.8400000x10^8");

  Number g("0.00000000987234");
  REQUIRE(g.toString() == "9.8723400x10^-9");

  Number h("130000000000000");
  REQUIRE(h.toString() == "1.3000000x10^14");
}

TEST_CASE("Numbers can check equality",
          "[Number::operator==, Number::operator!=]") {
  Number a{"11"};
  Number b{"11"};
  REQUIRE(a == b);

  Number c{"11"};
  Number d{"12"};
  REQUIRE(c != d);

  Number e{"0.5"};
  Number f{"5"};
  REQUIRE(e != f);
}

TEST_CASE("Numbers can compare non-inclusively",
          "[Number::operator<, Number::operator>]") {
  Number a{"37"};
  Number b{"15"};
  REQUIRE(a > b);
  REQUIRE(b < a);

  Number c{"120"};
  Number d{"-120"};
  REQUIRE(c > d);
  REQUIRE(d < c);

  Number e{"2.5"};
  Number f{"0.25"};
  REQUIRE(e > f);
  REQUIRE(f < e);

  Number g{"-82"};
  Number h{"-84"};
  REQUIRE(g > h);
  REQUIRE(h < g);

  Number i{"44"};
  Number j{"44"};
  REQUIRE_FALSE(i > j);
  REQUIRE_FALSE(i < j);
}

TEST_CASE("Numbers can compare inclusively",
          "[Number::operator<=, Number::operator>=]") {
  Number a{"85"};
  Number b{"23"};
  REQUIRE(a >= b);
  REQUIRE(b <= a);

  Number c{"8900"};
  Number d{"-8900"};
  REQUIRE(c >= d);
  REQUIRE(d <= c);

  Number e{"543"};
  Number f{"0.540"};
  REQUIRE(e >= f);
  REQUIRE(f <= e);

  Number g{"-782"};
  Number h{"-790"};
  REQUIRE(g >= h);
  REQUIRE(h <= g);

  Number i{"0.00007"};
  Number j{"0.00007"};
  REQUIRE_FALSE(i > j);
  REQUIRE_FALSE(i < j);
}

TEST_CASE("Numbers can add", "[Number::operator+]") {
  Number a{"1"};
  Number b{"1"};
  Number s = a + b;
  REQUIRE(s == Number("2"));

  Number c{"1"};
  Number d{"-1"};
  s = c + d;
  REQUIRE(s == Number("0"));

  Number e{"800"};
  Number f{"800"};
  s = e + f;
  REQUIRE(s == Number("1600"));

  Number g{"0.0025"};
  Number h{"0.0075"};
  s = g + h;
  REQUIRE(s == Number("0.01"));

  Number i{"89100"};
  Number j{"0.001"};
  s = i + j;
  REQUIRE(s == Number("89100.001"));

  Number k{"19840000"};
  Number l{"0.1"};
  s = k + l;
  REQUIRE(s == Number("19840000"));
}

TEST_CASE("Numbers can subtract", "[Number::operator-]") {
  Number a{"1"};
  Number b{"1"};
  Number s = a - b;
  REQUIRE(s == Number("0"));

  Number c{"1"};
  Number d{"-1"};
  s = c - d;
  REQUIRE(s == Number("2"));

  Number e{"800"};
  Number f{"715"};
  s = e - f;
  REQUIRE(s == Number("85"));

  Number g{"0.0025"};
  Number h{"0.0075"};
  s = g - h;
  REQUIRE(s == Number("-0.005"));

  Number i{"89100"};
  Number j{"0.001"};
  s = i - j;
  REQUIRE(s == Number("89099.999"));

  Number k{"19840000"};
  Number l{"0.1"};
  s = k - l;
  REQUIRE(s == Number("19840000"));
}

TEST_CASE("Numbers can multiply", "[Number::operator*]") {
  Number a{"0"};
  Number b{"10.78"};
  Number s = a * b;
  REQUIRE(s == Number("0"));

  Number c{"1"};
  Number d{"576.3365"};
  s = c * d;
  REQUIRE(s == Number("576.3365"));

  Number e{"7.1873"};
  Number f{"5"};
  s = e * f;
  REQUIRE(s == Number("35.9365"));

  Number g{"8.1109"};
  Number h{"-0.937"};
  s = g * h;
  REQUIRE(s == Number("-7.5999133"));

  Number i{"-300.001"};
  Number j{"-62"};
  s = i * j;
  REQUIRE(s == Number("18600.062"));

  Number k{"0.000005"};
  Number l{"0.0112"};
  s = k * l;
  REQUIRE(s == Number("0.000000056"));
}
