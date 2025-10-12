#include <iostream>
#include <string>

#include "number.h"

using std::string;

int main() {
  Number a{"1493.8295"};
  Number b{"3.84921"};
  Number s = a * b;
  std::cout << a.toString() << "\n";
  std::cout << b.toString() << "\n";
  std::cout << s.toString() << "\n";
  return 0;
}
