#pragma once
#include "../../AST/Value/Value.hpp"
#include <unordered_map>
#include <string>
class Environment
{
    std::unordered_map<std::string, Value> values;
    std::shared_ptr<Environment> parent;

public:
    void define(std::string, const Value &);
    const Value &get(std::string);
    void assign(std::string, const Value &);
};
