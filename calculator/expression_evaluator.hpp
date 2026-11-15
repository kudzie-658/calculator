#pragma once

#include <cstddef>
#include <string_view>

class ExpressionEvaluator {
public:
    struct [[nodiscard]] Result {
        double value = 0.0;
        bool error = true;

        constexpr Result() noexcept = default;
        constexpr Result(double v, bool e) noexcept : value(v), error(e) {}

        [[nodiscard]] constexpr explicit operator bool() const noexcept {
            return !error;
        }
        [[nodiscard]] constexpr auto operator*() const noexcept -> double {
            return value;
        }
    };

    // Main entry: parse entire expression, ensure no trailing garbage
    [[nodiscard]] static auto evaluate(std::string_view expression) noexcept
        -> Result {
        Parser p(expression);
        double val = p.parse_expression();
        p.skip_spaces();
        if (p.error || !p.eof()) {
            return Result{}; // error = true
        }
        return Result{ val, false };
    }

private:
    struct Parser {
        std::string_view sv;
        std::size_t pos = 0;
        bool error = false;

        explicit constexpr Parser(std::string_view s) noexcept : sv(s) {}

        [[nodiscard]] constexpr bool eof() const noexcept {
            return pos >= sv.size();
        }

        [[nodiscard]] constexpr char peek() const noexcept {
            return eof() ? '\0' : sv[pos];
        }

        constexpr void advance() noexcept {
            pos += static_cast<std::size_t>(!eof());
        }

        // Faster than std::isspace — no locale overhead, easily inlined
        [[nodiscard]] static constexpr bool is_space(char c) noexcept {
            return c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f' ||
                c == '\v';
        }

        [[nodiscard]] static constexpr bool is_digit(char c) noexcept {
            return c >= '0' && c <= '9';
        }

        constexpr void skip_spaces() noexcept {
            while (!eof() && is_space(peek()))
                advance();
        }

        // expression = term { ('+' | '-') term }
        [[nodiscard]] constexpr double parse_expression() noexcept {
            double lhs = parse_term();
            if (error) {
                return 0.0;
            }

            while (true) {
                skip_spaces();
                char op = peek();
                if (op != '+' && op != '-') {
                    break;
                }
                advance();
                double rhs = parse_term();
                if (error) {
                    return 0.0;
                }
                lhs = (op == '+') ? (lhs + rhs) : (lhs - rhs);
            }
            return lhs;
        }

        // term = factor { ('*' | '/') factor }
        [[nodiscard]] constexpr double parse_term() noexcept {
            double lhs = parse_factor();
            if (error) {
                return 0.0;
            }

            while (true) {
                skip_spaces();
                char op = peek();
                if (op != '*' && op != '/')
                    break;
                advance();
                double rhs = parse_factor();
                if (error) {
                    return 0.0;
                }
                if (op == '*') {
                    lhs *= rhs;
                }
                else {
                    if (rhs == 0.0) {
                        error = true;
                        return 0.0;
                    } // div-by-zero guard
                    lhs /= rhs;
                }
            }
            return lhs;
        }

        // factor = ('+' | '-') factor | number | '(' expression ')'
        [[nodiscard]] constexpr auto parse_factor() noexcept -> double {
            skip_spaces();

            // Unary plus/minus
            char op = peek();
            if (op == '+' || op == '-') {
                advance();
                double val = parse_factor();
                return (op == '-') ? -val : val;
            }

            // Parenthesized sub-expression
            if (peek() == '(') {
                advance();
                double val = parse_expression();
                if (error) {
                    return 0.0;
                }
                skip_spaces();
                if (peek() != ')') {
                    error = true;
                    return 0.0;
                }
                advance();
                return val;
            }

            return parse_number();
        }

        // number = digit+ [ '.' digit* ]
        [[nodiscard]] constexpr double parse_number() noexcept {
            skip_spaces();
            std::size_t start = pos;
            bool has_digits = false;

            while (!eof() && is_digit(peek())) {
                advance();
                has_digits = true;
            }

            if (peek() == '.') {
                advance();
                while (!eof() && is_digit(peek())) {
                    advance();
                    has_digits = true;
                }
            }

            if (!has_digits) {
                error = true;
                return 0.0;
            }

            return fast_atof(start, pos);
        }

        // Manual conversion: no exceptions, no allocations, no locale locks
        [[nodiscard]] constexpr double fast_atof(std::size_t start,
            std::size_t end) const noexcept {
            double integer_part = 0.0;
            double fractional_part = 0.0;
            double divisor = 1.0;
            bool in_fraction = false;

            for (std::size_t i = start; i < end; ++i) {
                char c = sv[i];
                if (c == '.') {
                    in_fraction = true;
                }
                else {
                    int digit = c - '0';
                    if (!in_fraction) {
                        integer_part = (integer_part * 10.0) + static_cast<double>(digit);
                    }
                    else {
                        fractional_part =
                            (fractional_part * 10.0) + static_cast<double>(digit);
                        divisor *= 10.0;
                    }
                }
            }
            return integer_part + (fractional_part / divisor);
        }
    };
};
