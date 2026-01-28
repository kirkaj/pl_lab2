#pragma once
#include "ControlFlowGraph.h"
#include "AST.h"
#include <string>
#include <memory>

class ControlFlowGraphPrinter {
public:
    ControlFlowGraphPrinter() = default;
    std::string print(const std::shared_ptr<ControlFlowGraph>& cfg) const;

private:
    std::string basicBlockContentToString(const BasicBlockNode* block) const;
    std::string typeToString(const ast::Type& type) const;
    std::string sanitizeString(const std::string& input) const;
    std::string statementToString(const ast::Statement* stmt) const;
    std::string expressionToString(const ast::Expression* expr) const;
    std::string getBinaryOpString(ast::BinaryOp op) const;
};