#include "./Environment.hpp"

void Environment::define(std::string name, const Value &value)
{
    if (this->values.contains(name))
        throw std::runtime_error("This variable already has an assignment.");

    this->values.insert({name, value});
}

const Value &Environment::get(std::string name)
{
    if (!this->values.contains(name))
        throw std::runtime_error("Undefined variable");

    return this->values.at(name);
}

void Environment::assign(std::string name, const Value &value)
{
    if (!this->values.contains(name))
        throw std::runtime_error("This variable has not been assigned yet");

    this->values[name] = value;
}
