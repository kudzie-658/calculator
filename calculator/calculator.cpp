#include "calculator.hpp"
#include <cassert>
#include <print>

auto main() -> int {
	Calculator calc{ "4-3*(9-3) / 3*56" };
	assert(calc.prepare());
	double answer = calc.get_answer();
	std::println("Results: {}", answer);
	return 0;
}
