#include "ControlFlowGraphBuilder.h"
#include "ControlFlowGraph.h"

using namespace ast;

std::shared_ptr<BasicBlockNode> ControlFlowGraphBuilder::createNewBlock() 
{
    return currentCFG->createBlock();
}


std::shared_ptr<BasicBlockNode> ControlFlowGraphBuilder::ensureOpenBlock() 
{
    if (!currentOpenBlock) {
        currentOpenBlock = createNewBlock();
    }
    return currentOpenBlock;
}


std::shared_ptr<ControlFlowGraph> ControlFlowGraphBuilder::build(const std::shared_ptr<ast::FunctionDefinition>& funcDef) {
    currentCFG = std::make_shared<ControlFlowGraph>();
    
    currentOpenBlock = createNewBlock();
    
    visitBlock(funcDef->body.get());

    auto exitBlock = createNewBlock();
    if (currentOpenBlock) {
        currentOpenBlock->nextDefault = exitBlock;
    }

    return currentCFG;
}

FlowResult ControlFlowGraphBuilder::dispatch(const Statement* stmt) {
    if (!stmt) return {currentOpenBlock, currentOpenBlock};

    if (const auto* n = dynamic_cast<const VarDeclaration*>(stmt)) 
        return visitVarDeclaration(n);
    if (const auto* n = dynamic_cast<const ExpressionStatement*>(stmt)) 
        return visitExpressionStatement(n);
    if (const auto* n = dynamic_cast<const IfStatement*>(stmt)) 
        return visitIfStatement(n);
    if (const auto* n = dynamic_cast<const WhileStatement*>(stmt)) 
        return visitWhileStatement(n);
    
    ensureOpenBlock();
    return {currentOpenBlock, currentOpenBlock};
}

FlowResult ControlFlowGraphBuilder::visitVarDeclaration(const VarDeclaration* node) {
    auto block = ensureOpenBlock();
    if (node) {
        block->statements->statements.push_back(std::make_shared<ast::VarDeclaration>(*node));
    }
    return {block, block};
}

FlowResult ControlFlowGraphBuilder::visitExpressionStatement(const ExpressionStatement* node) {
    auto block = ensureOpenBlock();
    if (node) {
        block->statements->statements.push_back(std::make_shared<ast::ExpressionStatement>(*node));
    }    
    return {block, block};
}

FlowResult ControlFlowGraphBuilder::visitBlock(const Block* node) {
    if (!node) return {currentOpenBlock, currentOpenBlock};
    
    std::shared_ptr<BasicBlockNode> startNode = ensureOpenBlock();
    for (const auto& stmtPtr : node->statements) {
        dispatch(stmtPtr.get());
    }
    return {startNode, currentOpenBlock};
}

FlowResult ControlFlowGraphBuilder::visitIfStatement(const IfStatement* node) {
    auto entryBlock = ensureOpenBlock();

    if (node->condition) {
        auto condStmt = std::make_shared<ast::ExpressionStatement>();
        condStmt->expr = node->condition;
        entryBlock->statements->statements.push_back(condStmt);
    }

    auto thenBlock = createNewBlock(); 
    auto elseBlock = createNewBlock();
    auto exitBlock = createNewBlock();

    entryBlock->nextConditional = thenBlock;
    entryBlock->nextDefault = elseBlock;

    currentOpenBlock = thenBlock;
    if (node->thenBlock) { 
        visitBlock(node->thenBlock.get());
    }
    if (currentOpenBlock) {
        currentOpenBlock->nextDefault = exitBlock;
    }

    currentOpenBlock = elseBlock;
    if (node->elseBlock) {
        visitBlock(node->elseBlock.get());
    }
    if (currentOpenBlock) {
        currentOpenBlock->nextDefault = exitBlock;
    }

    currentOpenBlock = exitBlock;
    return { entryBlock, exitBlock };
}

FlowResult ControlFlowGraphBuilder::visitWhileStatement(const WhileStatement* node) {
    auto preHeader = currentOpenBlock;
    
    auto condBlock = createNewBlock();
    if (preHeader) preHeader->nextDefault = condBlock;

    if (node->condition) {
        auto condStmt = std::make_shared<ast::ExpressionStatement>();
        condStmt->expr = node->condition;
        condBlock->statements->statements.push_back(condStmt);
    }

    auto bodyBlock = createNewBlock();
    auto exitBlock = createNewBlock();

    condBlock->nextConditional = bodyBlock;
    condBlock->nextDefault = exitBlock;

    currentOpenBlock = bodyBlock;
    if (node->body) {
        visitBlock(node->body.get());
    }
    
    if (currentOpenBlock) {
        currentOpenBlock->nextDefault = condBlock;
    }

    currentOpenBlock = exitBlock;
    return { condBlock, exitBlock };
}