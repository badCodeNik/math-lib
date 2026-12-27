#include <math.hpp>
#include <stdio.h>

int main() {
  int result{0};

  if (math::factorial(3, result)) {
    printf("Result %d\n", result);
  }
}
