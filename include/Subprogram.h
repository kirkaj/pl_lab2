#pragma once
#include <string>
#include <memory>
#include "AST.h"
#include "ControlFlowGraph.h"
struct CFG;

namespace ast {
    struct Subprogram {
        std::string sourcePath;
        
        std::shared_ptr<ast::FunctionDefinition> astRoot;
        std::shared_ptr<ControlFlowGraph> controlFlowGraph;

        Subprogram(std::string path) 
            : sourcePath(std::move(path)) {}

        void set(std::shared_ptr<ast::FunctionDefinition>  ast,std::shared_ptr<ControlFlowGraph> cfg)
        {
            astRoot=ast;
            controlFlowGraph=cfg;
        }
    };

}