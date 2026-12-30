#pragma once
#include <climits>

namespace math {

enum class OperationResult : unsigned char {
  Success = 0,
  DivisionByZero = 1,
  Overflow = 2,
  InvalidOperand = 3,
};

inline OperationResult add(int a, int b, int &result) {
  if ((b > 0 && a > INT_MAX - b) || (b < 0 && a < INT_MIN - b)) {
    return OperationResult::Overflow;
  }
  result = a + b;
  return OperationResult::Success;
}

inline OperationResult subtract(int a, int b, int &result) {
  if ((b > 0 && a < INT_MIN + b) || (b < 0 && a > INT_MAX + b)) {
    return OperationResult::Overflow;
  }

  result = a - b;
  return OperationResult::Success;
}
inline OperationResult multiply(int a, int b, int &result) {
  if ((a > 0 && b > 0 && a > INT_MAX / b) ||
      (a < 0 && b < 0 && a < INT_MAX / b) ||
      (a > 0 && b < 0 && b < INT_MIN / a) ||
      (a < 0 && b > 0 && a < INT_MIN / b)) {
    return OperationResult::Overflow;
  }

  result = a * b;
  return OperationResult::Success;
}

inline OperationResult divide(int a, int b, int &result) {
  if (b == 0) {
    return OperationResult::DivisionByZero;
  }
  if (a == INT_MIN && b == -1) {
    return OperationResult::Overflow;
  }

  result = a / b;
  return OperationResult::Success;
}

inline OperationResult power(int a, int exponent, int &result) {
  if (exponent < 0) {
    return OperationResult::InvalidOperand;
  }

  int product{1};
  while (exponent > 0) {
    if (exponent % 2 != 0) {
      const auto status = multiply(product, a, product);
      if (status != OperationResult::Success) {
        return status;
      }
    }

    exponent /= 2;
    if (exponent > 0) {
      const auto status = multiply(a, a, a);
      if (status != OperationResult::Success) {
        return status;
      }
    }
  }
  result = product;
  return OperationResult::Success;
}

inline OperationResult factorial(int a, int &result) {
  constexpr int maxFactorialInput = 12;
  if (a < 0) {
    return OperationResult::InvalidOperand;
  }

  if (a > maxFactorialInput) {
    return OperationResult::Overflow;
  }

  if (a == 0 || a == 1) {
    result = 1;
    return OperationResult::Success;
  }

  int previous{0};

  const OperationResult factorialResult = factorial(a - 1, previous);
  if (factorialResult != OperationResult::Success) {
    return factorialResult;
  }

  return multiply(a, previous, result);
}

} // namespace math
