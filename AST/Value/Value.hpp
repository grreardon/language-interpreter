#pragma once

#include <memory>
#include <variant>
#include <vector>
#include <string>
// TODO: have value for arr too

class Environment;
class FunctionStmt;
struct FuncEnv
{
    const FunctionStmt *stmt;
    std::shared_ptr<Environment> env;
};
using Value = std::variant<std::monostate, std::string, char, double, bool, std::shared_ptr<FuncEnv>>;
Value add(const Value &left, const Value &right);
Value subtract(const Value &left, const Value &right);
Value multiply(const Value &left, const Value &right);
Value divide(const Value &left, const Value &right);
Value logical_or(const Value &left, const Value &right);
Value logical_and(const Value &left, const Value &right);
Value cmp(const Value &left, const Value &right, int op);
Value bit_or(const Value &left, const Value &right);
Value bit_xor(const Value &left, const Value &right);
Value bit_and(const Value &left, const Value &right);
Value shift(const Value &left, const Value &right, int op);
Value power(const Value &left, const Value &right);
Value modulo(const Value &left, const Value &right);
Value negate(const Value &val);
Value logical_not(const Value &val);
Value bitwise_not(const Value &val);
