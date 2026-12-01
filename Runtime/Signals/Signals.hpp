#pragma once

#include "../../AST/Value/Value.hpp"

class BreakSignal
{
};
class ContinueSignal
{
};
class ReturnSignal
{
public:
    Value val;
};
