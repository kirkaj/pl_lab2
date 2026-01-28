#include "CallGraph.h"
#include <iostream>
namespace ast {

void CallGraphBuilder::build(std::shared_ptr<CallGraph> graph) {
    for (auto const& [name, sub] : graph->subprogramCollection) {
        if (sub->astRoot && sub->astRoot->body) {
            findCalls(sub->astRoot->body, name, *graph);
        }
    }
}

void CallGraphBuilder::findCalls(std::shared_ptr<ast::Node> node, const std::string& caller, CallGraph& graph) {
    if (!node) return;

if (auto call = std::dynamic_pointer_cast<ast::CallExpression>(node)) {
        if (auto varRef = std::dynamic_pointer_cast<ast::VarRefExpression>(call->callee)) {
            if (graph.subprogramCollection.count(varRef->name)) {
                graph.addCall(caller, varRef->name);
            }
        }
        
        // for (auto& arg : call->arguments) {
        //     findCalls(arg, caller, graph);
        // }
    }

    if (auto block = std::dynamic_pointer_cast<ast::Block>(node)) {
        for (auto& stmt : block->statements) 
            findCalls(stmt, caller, graph);
    }
    else if (auto exprStmt = std::dynamic_pointer_cast<ast::ExpressionStatement>(node)) {
        findCalls(exprStmt->expr, caller, graph);
    }

    else if (auto ifStmt = std::dynamic_pointer_cast<ast::IfStatement>(node)) {
        findCalls(ifStmt->condition, caller, graph);
        findCalls(ifStmt->thenBlock, caller, graph);
        findCalls(ifStmt->elseBlock, caller, graph);
    } 
    else if (auto whileStmt = std::dynamic_pointer_cast<ast::WhileStatement>(node)) {
        findCalls(whileStmt->condition, caller, graph);
        findCalls(whileStmt->body, caller, graph);
    } 
    else if (auto assign = std::dynamic_pointer_cast<ast::AssignmentExpression>(node)) {
        findCalls(assign->value, caller, graph);
    } 
    else if (auto binOp = std::dynamic_pointer_cast<ast::BinaryExpression>(node)) {
        findCalls(binOp->left, caller, graph);
        findCalls(binOp->right, caller, graph);
    }
}

} 