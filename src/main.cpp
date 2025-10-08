#include <iostream>
#include <string>

#include "number.h"

using std::string;

int main() {
  Number a("0.0025");
  Number b("0.0075");
  Number s = a - b;
  std::cout << a.toString() << "\n";
  std::cout << b.toString() << "\n";
  std::cout << s.toString() << "\n";
  return 0;
}
