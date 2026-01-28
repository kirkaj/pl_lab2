#pragma once
#include "AST.h"
#include <memory>

struct BasicBlockNode;
class ControlFlowGraph;

struct FlowResult {
    std::shared_ptr<BasicBlockNode> startBlock;
    std::shared_ptr<BasicBlockNode> endBlock;
};

class ControlFlowGraphBuilder {
public:
    ControlFlowGraphBuilder() = default;
    std::shared_ptr<ControlFlowGraph> build(const std::shared_ptr<ast::FunctionDefinition>& funcDef);

private:
    std::shared_ptr<ControlFlowGraph> currentCFG;
    std::shared_ptr<BasicBlockNode> currentOpenBlock;
    int nextBlockID = 0;

    std::shared_ptr<BasicBlockNode> createNewBlock();
    std::shared_ptr<BasicBlockNode> ensureOpenBlock();
    
    FlowResult dispatch(const ast::Statement* stmt);
    FlowResult visitFuncDef(const ast::FunctionDefinition* node);
    FlowResult visitBlock(const ast::Block* node);
    FlowResult visitIfStatement(const ast::IfStatement* node);
    FlowResult visitWhileStatement(const ast::WhileStatement* node);
    FlowResult visitDoLoopStatement(const ast::DoLoopStatement* node);
    FlowResult visitVarDeclaration(const ast::VarDeclaration* node);
    FlowResult visitExpressionStatement(const ast::ExpressionStatement* node);
    FlowResult visitBreakStatement(const ast::BreakStatement* node);
};