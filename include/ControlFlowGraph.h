#pragma once
#include "cfg_nodes.h"
#include <vector>
#include <memory>

class ControlFlowGraph {
public:
    ControlFlowGraph() = default;

    std::shared_ptr<BasicBlockNode> createBlock() {
        int newID = static_cast<int>(nodes.size());
        auto block = std::make_shared<BasicBlockNode>(newID);
        nodes.push_back(block);
        return block;
    }


    std::vector<std::shared_ptr<BasicBlockNode>>& getNodeVector() {
        return nodes;
    }

    const std::vector<std::shared_ptr<BasicBlockNode>>& getNodeVector() const {
        return nodes;
    }

    std::shared_ptr<BasicBlockNode> getEntryBlock() const {
        return nodes.empty() ? nullptr : nodes.front();
    }

    std::shared_ptr<BasicBlockNode> getExitBlock() const {
        return nodes.empty() ? nullptr : nodes.back();
    }

private:
    std::vector<std::shared_ptr<BasicBlockNode>> nodes;
};