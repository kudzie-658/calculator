#pragma once
#include "expression_evaluator.hpp"
#include <string>
#include <utility>

class Calculator {
private:
    std::string m_expression;
    double m_answer;

public:
    [[nodiscard]] auto get_answer() const -> double { return m_answer; }
    Calculator(std::string expression) : m_expression{ std::move(expression) } {}

    auto prepare() -> bool {
        auto result = ExpressionEvaluator::evaluate(m_expression);
        bool success = !result.error;
        if (success) {
            m_answer = result.value;
        }

        return success;
    }
};
