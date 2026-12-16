#include "census_formula.h"

#include <cerrno>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <string>
#include <utility>

namespace
{
long double checked(long double value)
{
    if (!std::isfinite(value))
        throw std::domain_error("Census expression result is out of range");
    return value;
}

long double number(const char *text, char *&end)
{
    errno = 0;
    const long double value = std::strtold(text, &end);
    if (text == end || errno == ERANGE || !std::isfinite(value))
        throw std::domain_error("Invalid number in Census expression");
    return value;
}

long double field_number(const CensusRecord &record, CensusField field)
{
    const std::string text = record.number(field);
    char *end = nullptr;
    const long double value = number(text.c_str(), end);
    if (*end)
        throw std::domain_error("Census expression references a nonnumeric field");
    return value;
}

long double arithmetic(char op, long double left, long double right)
{
    if ((op == '/' || op == '%') && right == 0)
        throw std::domain_error("Division by zero in Census expression");
    switch (op)
    {
    case '+': return checked(left + right);
    case '-': return checked(left - right);
    case '*': return checked(left * right);
    case '/': return checked(left / right);
    case '%': return checked(std::fmod(left, right));
    case '^': return checked(std::pow(left, right));
    default: throw std::logic_error("Invalid Census arithmetic operator");
    }
}

using UnaryFunction = long double (*)(long double value);

UnaryFunction math_function(std::string_view name)
{
    if (name == "s" || name == "sin")
        return std::sin;
    if (name == "c" || name == "cos")
        return std::cos;
    if (name == "a" || name == "atan")
        return std::atan;
    if (name == "l" || name == "log")
        return std::log;
    if (name == "e" || name == "exp")
        return std::exp;
    if (name == "sqrt")
        return std::sqrt;
    throw std::invalid_argument("Unknown Census formula function: " +
                                std::string(name));
}

#ifdef HAVE_CYL_BESSEL_J
long double bessel(long double order, long double angle)
{
    if (std::trunc(order) != order)
        throw std::domain_error("The Bessel function requires an integer order");

    // The standard function takes positive order and argument. An odd
    // order changes sign for each negative input.
    const bool odd = std::fmod(std::abs(order), 2.0L) == 1.0L;
    const long double magnitude = std::cyl_bessel_j(std::abs(order), std::abs(angle));
    const bool negate = odd && ((order < 0) != (angle < 0));
    return checked(negate ? -magnitude : magnitude);
}
#endif

class FormulaParser
{
public:
    FormulaParser(std::string_view text, CensusFormat format)
        : text_(text), format_(format)
    {
    }

    CensusFormula parse()
    {
        CensusFormula expression = sum();
        if (peek() != '\0')
            throw std::invalid_argument("Unexpected text after Census expression");
        return expression;
    }

private:
    char peek()
    {
        while (position_ < text_.size() &&
               std::isspace(static_cast<unsigned char>(text_[position_])))
            ++position_;
        return position_ == text_.size() ? '\0' : text_[position_];
    }

    bool accept(char token)
    {
        if (peek() != token)
            return false;
        ++position_;
        return true;
    }

    void expect(char token)
    {
        if (!accept(token))
            throw std::invalid_argument(std::string("Expected '") + token +
                                        "' in Census expression");
    }

    static CensusFormula binary(char op, CensusFormula left, CensusFormula right)
    {
        return [op, left = std::move(left), right = std::move(right)](
                   const CensusRecord &record) {
            return arithmetic(op, left(record), right(record));
        };
    }

    CensusFormula sum()
    {
        CensusFormula result = product();
        for (char op = peek(); op == '+' || op == '-'; op = peek())
        {
            ++position_;
            result = binary(op, std::move(result), product());
        }
        return result;
    }

    CensusFormula product()
    {
        CensusFormula result = power();
        for (char op = peek(); op == '*' || op == '/' || op == '%'; op = peek())
        {
            ++position_;
            result = binary(op, std::move(result), power());
        }
        return result;
    }

    CensusFormula power()
    {
        // As in bc, a unary sign binds before exponentiation. Exponents
        // associate from right to left.
        CensusFormula left = signed_operand();
        if (accept('^'))
            return binary('^', std::move(left), power());
        return left;
    }

    CensusFormula signed_operand()
    {
        if (accept('+'))
            return signed_operand();
        if (accept('-'))
        {
            CensusFormula operand = signed_operand();
            return [operand = std::move(operand)](const CensusRecord &record) {
                return -operand(record);
            };
        }
        return primary();
    }

    CensusFormula primary()
    {
        if (accept('('))
        {
            CensusFormula value = sum();
            expect(')');
            return value;
        }

        const char first = peek();
        if (std::isdigit(static_cast<unsigned char>(first)) || first == '.')
        {
            const char *start = text_.c_str() + position_;
            char *end = nullptr;
            const long double value = number(start, end);
            position_ += end - start;
            return [value](const CensusRecord &) { return value; };
        }
        if (!std::isalpha(static_cast<unsigned char>(first)))
            throw std::invalid_argument("Expected a Census field, function, or number");

        const std::size_t start = position_++;
        while (position_ < text_.size() &&
               (std::isalnum(static_cast<unsigned char>(text_[position_])) ||
                text_[position_] == '_'))
            ++position_;
        const std::string_view name =
            std::string_view(text_).substr(start, position_ - start);

        if (std::isupper(static_cast<unsigned char>(first)))
        {
            const CensusField field = census_field(format_, name);
            return [field](const CensusRecord &record) {
                return field_number(record, field);
            };
        }
        return function(name);
    }

    CensusFormula function(std::string_view name)
    {
        expect('(');
        CensusFormula argument = sum();

#ifdef HAVE_CYL_BESSEL_J
        if (name == "j")
        {
            expect(',');
            CensusFormula angle = sum();
            expect(')');
            return [order = std::move(argument), angle = std::move(angle)](
                       const CensusRecord &record) {
                return bessel(order(record), angle(record));
            };
        }
#endif

        expect(')');
        const UnaryFunction evaluate = math_function(name);
        return [evaluate, argument = std::move(argument)](const CensusRecord &record) {
            return checked(evaluate(argument(record)));
        };
    }

    std::string text_;
    std::size_t position_ = 0;
    CensusFormat format_;
};
}

CensusFormula compile_census_formula(std::string_view formula, CensusFormat format)
{
    if (formula.size() >= 500)
        throw std::invalid_argument("Census formulas must be shorter than 500 characters");
    return FormulaParser(formula, format).parse();
}
