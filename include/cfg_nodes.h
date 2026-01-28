#pragma once

#include "AST.h" 
#include <vector>
#include <string>
#include <memory>

struct BasicBlockNode; 

enum class transferType {
    UncondJump,    
    CondBranch,    
    FallThrough,   
};

struct Edge {
    const BasicBlockNode* sourceBlock; 
    const BasicBlockNode* targetBlock;
    transferType type;

    explicit Edge(const BasicBlockNode* source,
                  const BasicBlockNode* target, 
                  transferType t)
        : sourceBlock(source), targetBlock(target), type(t) {}
};

struct BasicBlockNode {
public:
    int ID;
    std::shared_ptr<ast::Block> statements; 
    
    // std::vector<Edge> incomingEdgeVector;
    // std::vector<Edge> outgoingEdgeVector;

    std::shared_ptr<BasicBlockNode> nextDefault; 
    std::shared_ptr<BasicBlockNode> nextConditional; 
    

    explicit BasicBlockNode(int id, std::shared_ptr<ast::Block> block = nullptr) 
        : ID(id), statements(std::make_shared<ast::Block>()) {}
    
    virtual ~BasicBlockNode() = default;
};