#pragma once
#include "limits.h"
#include <climits>

namespace math {

inline bool add(int a, int b, int &result) {
  if (b > 0 && a > INT_MAX - b) {
    return false;
  }
  result = a + b;
  return true;
}

inline bool subtract(int a, int b, int &result) {
  if ((b > 0 && a < INT_MIN + b) || (b < 0 && a > INT_MAX + b)) {
    return false;
  }

  result = a - b;
  return true;
}
inline bool multiply(int a, int b, int &result) {
  if (a > 0 && b > 0 && a > INT_MAX / b) {
    return false;
  }

  if (a < 0 && b < 0 && a < INT_MAX / b) {
    return false;
  }

  if (a > 0 && b < 0 && b < INT_MIN / a) {
    return false;
  }

  if (a < 0 && b > 0 && a < INT_MIN / b) {
    return false;
  }
  result = a * b;
  return true;
}

inline bool divide(int a, int b, int &result) {
  if (b == 0) {
    return false;
  }
  if (a == INT_MIN && b == -1) {
    return false;
  }

  result = a / b;
  return true;
}

inline bool power(int a, int exponent, int &result) {
  if (exponent < 0) {
    return false;
  }

  int subject{1};

  for (int i = 0; i < exponent; ++i) {
    if (!multiply(subject, a, subject)) {
      return false;
    }
  }
  result = subject;
  return true;
}

inline bool factorial(int a, int &result) {
  constexpr int maxFactorialInput = 12;
  if (a < 0 || a > maxFactorialInput) {
    return false;
  }

  if (a == 0 || a == 1) {
    result = 1;
    return true;
  }

  int previous{0};

  if (!factorial(a - 1, previous)) {
    return false;
  }

  return multiply(a, previous, result);
}

} // namespace math
//
