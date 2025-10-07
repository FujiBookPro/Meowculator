#include <iostream>
#include <string>

#include "number.h"

using std::string;

int main() {
  Number a("100");
  Number b("0.001");
  std::cout << a.toString() << "\n";
  std::cout << b.toString() << "\n";
  return 0;
}
