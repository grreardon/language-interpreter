#include "./Interpreter.hpp"
#include "../../AST/Value/Value.hpp"
#include "../../parser.tab.h"
#include "../Helpers/CheckTruthy.hpp"
#include "../Signals/Signals.hpp"
Value Interpreter::visitLiteralExpr(const LiteralExpr *expr)
{
    Value result = std::visit(
        [](const auto &x) -> Value
        {
            return x;
        },
        expr->value);

    return result;
}
Value Interpreter::visitBinaryExpr(const BinaryExpr *expr)
{
    Value left = evaluate(expr->left.get());
    if (expr->op == OR && checkTruthy(left))
        return true;
    if (expr->op == AND && !checkTruthy(left))
        return false;
    Value right = evaluate(expr->right.get());

    switch (expr->op)
    {
    case '+':
        return add(left, right);
    case '-':
        return subtract(left, right);
    case '*':
        return multiply(left, right);
    case '/':
        return divide(left, right);
    case OR:
        return logical_or(left, right);
    case AND:
        return logical_and(left, right);
    case '<':
    case '>':
    case LEQ:
    case GEQ:
    case EQ:
    case NEQ:
        return cmp(left, right, expr->op);
    case '|':
        return bit_or(left, right);
    case '^':
        return bit_xor(left, right);
    case '&':
        return bit_and(left, right);
    case SL:
    case SR:
        return shift(left, right, expr->op);
    case POW:
        return power(left, right);
    case '%':
        return modulo(left, right);
    }
    throw std::runtime_error("Unknown binary operator");
};

Value Interpreter::visitUnaryExpr(const UnaryExpr *expr)
{
    Value val = evaluate(expr->expr.get());
    switch (expr->op)
    {
    case '!':
        return logical_not(val);
    case '~':
        return bitwise_not(val);
    case '-':
        return negate(val);
    }
    throw std::runtime_error("Invalid Unary expr");
}
Value Interpreter::visitVariableExpr(const VariableExpr *expr)
{
    return this->env->get(expr->name);
}
Value Interpreter::visitCallExpr(const CallExpr *expr)
{
    Value callee = evaluate(expr->callee.get());
    if (auto v = std::get_if<std::shared_ptr<FuncEnv>>(&callee))
    {
        const FuncEnv &func = **v;
        const auto &params = func.stmt->params;
        std::vector<Value> args;
        for (auto &e : expr->arguments)
        {
            args.push_back(evaluate(e.get()));
        }
        auto call_env = std::make_shared<Environment>(func.env);
        if (params.size() != args.size())
            throw std::runtime_error("Function '" + func.stmt->name + "' expects " +
                                     std::to_string(params.size()) + " arguments but got " +
                                     std::to_string(args.size()));
        for (size_t i = 0; i < params.size(); i++)
        {
            call_env->define(params[i], args[i]);
        }
        auto prev = env;
        env = call_env;

        try
        {
            for (auto &s : func.stmt->body->statements)
            {
                execute(s.get());
            }
        }
        catch (const ReturnSignal &ret)
        {
            env = prev;
            return ret.val;
        }
        catch (const BreakSignal &)
        {
            env = prev;
            throw std::runtime_error("Break used not in a loop");
        }
        catch (const ContinueSignal &)
        {
            env = prev;
            throw std::runtime_error("Continue used not in a loop");
        }
        catch (...)
        {
            env = prev;
            throw;
        }
        env = prev;
        return Value{};
    }
    else
    {
        throw std::runtime_error("Not callable");
    }
}
Value visitArrayExpr(const ArrayExpr *);
Value visitIndexExpr(const IndexExpr *);
Value visitMemberExpr(const MemberExpr *);
void Interpreter::visitLetStmt(const LetStmt *stmt)
{
    Value val = evaluate(stmt->value.get());

    this->env->define(stmt->identifier, val);
}
void Interpreter::visitAssignmentStmt(const AssignmentStmt *stmt)
{
    Value val = evaluate(stmt->value.get());

    if (auto var = dynamic_cast<const VariableExpr *>(stmt->target.get()))
    {
        switch (stmt->op)
        {
        case PLUSEQUAL:
            val = add(this->env->get(var->name), val);
            break;
        case MINUSEQUAL:
            val = subtract(this->env->get(var->name), val);
            break;
        case MULTEQUAL:
            val = multiply(this->env->get(var->name), val);
            break;
        case DIVEQUAL:
            val = divide(this->env->get(var->name), val);
            break;
        case MODEQUAL:
            val = modulo(this->env->get(var->name), val);
            break;
        }
        this->env->assign(var->name, val);
        return;
    }
    throw std::runtime_error("Invalid assignment target");
}
void Interpreter::visitExprStmt(const ExprStmt *expr)
{
    evaluate(expr->expression.get());
}
void Interpreter::visitBlockStmt(const BlockStmt *stmt)
{
    auto prev = env;
    env = std::make_shared<Environment>(prev);
    try
    {
        for (auto &s : stmt->statements)
        {
            execute(s.get());
        }
    }
    catch (...)
    {
        env = prev;
        throw;
    }
    env = prev;
}
void Interpreter::visitIfStmt(const IfStmt *stmt)
{
    if (checkTruthy(evaluate(stmt->condition.get())))
    {
        execute(stmt->thenBranch.get());
    }
    else if (stmt->elseBranch != nullptr)
    {
        execute(stmt->elseBranch.get());
    }
}
void Interpreter::visitWhileStmt(const WhileStmt *stmt)
{
    while (checkTruthy(evaluate(stmt->expr.get())))
    {
        try
        {
            execute(stmt->body.get());
        }
        catch (const BreakSignal &)
        {
            break;
        }
        catch (const ContinueSignal &)
        {
        }
    }
}
void Interpreter::visitForStmt(const ForStmt *stmt)
{
    auto prev = env;
    env = std::make_shared<Environment>(env);
    try
    {
        Stmt *init = stmt->init.get();
        if (init != nullptr)
            execute(init);

        Expr *conditional = stmt->expr.get();
        while (checkTruthy(conditional != nullptr ? evaluate(conditional) : true))
        {
            Stmt *update = stmt->update.get();
            try
            {
                execute(stmt->body.get());
            }
            catch (const BreakSignal &)
            {
                break;
            }
            catch (const ContinueSignal &)
            {
            }
            if (update != nullptr)
                execute(update);
        }
        env = prev;
    }
    catch (...)
    {
        env = prev;
        throw;
    }
}
void Interpreter::visitFunctionStmt(const FunctionStmt *stmt)
{
    auto func_env = std::make_shared<FuncEnv>(FuncEnv{stmt, env});
    env->define(stmt->name, func_env);
}
void Interpreter::visitReturnStmt(const ReturnStmt *stmt)
{
    ReturnSignal signal;
    Expr *return_value = stmt->return_value.get();
    if (return_value != nullptr)
        signal.val = evaluate(return_value);

    throw signal;
}
void Interpreter::visitBreakStmt(const BreakStmt *)
{
    throw BreakSignal{};
}
void Interpreter::visitContinueStmt(const ContinueStmt *)
{
    throw ContinueSignal{};
}
