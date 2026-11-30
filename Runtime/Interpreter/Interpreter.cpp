#include "./Interpreter.hpp"
#include "../../AST/Value/Value.hpp"
#include "../../parser.tab.h"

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
};

// TODO: Need to implement all these for runtime
Value Interpreter::visitUnaryExpr(const UnaryExpr *expr)
{
    Value val = evaluate(expr->expr.get());
    switch (expr->op)
    {
    case '!':

    case '~':

    case '-':
    }
}
Value Interpreter::visitVariableExpr(const VariableExpr *expr)
{
    return this->env->get(expr->name);
}
Value visitCallExpr(const CallExpr *);
Value visitArrayExpr(const ArrayExpr *);
Value visitIndexExpr(const IndexExpr *);
Value visitMemberExpr(const MemberExpr *);
void visitLetStmt(const LetStmt *);
void visitAssignmentStmt(const AssignmentStmt *);
void visitExprStmt(const ExprStmt *);
void visitBlockStmt(const BlockStmt *);
void visitIfStmt(const IfStmt *);
void visitWhileStmt(const WhileStmt *);
void visitForStmt(const ForStmt *);
void visitFunctionStmt(const FunctionStmt *);
void visitReturnStmt(const ReturnStmt *);
void visitBreakStmt(const BreakStmt *);
void visitContinueStmt(const ContinueStmt *);
