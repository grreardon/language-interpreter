#include "./Environment.hpp"
#include <stdexcept>

Environment::Environment(std::shared_ptr<Environment> parent) : parent(std::move(parent)) {}

void Environment::define(const std::string &name, const Value &value)
{
    if (this->values.contains(name))
        throw std::runtime_error("Variable '" + name + "' is already defined in this scope");

    this->values.insert({name, value});
}

const Value &Environment::get(const std::string &name) const
{
    if (auto it = this->values.find(name); it != this->values.end())
        return it->second;

    if (this->parent)
        return this->parent->get(name);

    throw std::runtime_error("Undefined variable '" + name + "'");
}

void Environment::assign(const std::string &name, const Value &value)
{
    if (auto it = this->values.find(name); it != this->values.end())
    {
        it->second = value;
        return;
    }

    if (!this->parent)
        throw std::runtime_error("Undefined variable '" + name + "'");

    this->parent->assign(name, value);
}
