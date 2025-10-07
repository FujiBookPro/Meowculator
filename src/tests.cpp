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
