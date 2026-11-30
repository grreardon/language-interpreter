#pragma once
#include "../../AST/Value/Value.hpp"
#include <memory>
#include <string>
#include <unordered_map>
class Environment
{
    std::unordered_map<std::string, Value> values;
    std::shared_ptr<Environment> parent;

public:
    explicit Environment(std::shared_ptr<Environment> parent = nullptr);
    void define(const std::string &, const Value &);
    const Value &get(const std::string &) const;
    void assign(const std::string &, const Value &);
};
