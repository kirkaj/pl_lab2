#pragma once
#include <map>
#include <set>
#include <vector>
#include "Subprogram.h"

namespace ast {

    struct CallGraph {
        std::map<std::string, std::shared_ptr<Subprogram>> subprogramCollection;
        std::map<std::string, std::set<std::string>> edgeCollection;

        void addSubprogram(std::shared_ptr<Subprogram> sub) {
            subprogramCollection[sub->astRoot->name] = sub;
        }

        void addCall(const std::string& caller, const std::string& callee) {
            edgeCollection[caller].insert(callee);
        }
    };

    class CallGraphBuilder {
    public:
        void build(std::shared_ptr<CallGraph> graph);

    private:
        void findCalls(std::shared_ptr<ast::Node> node, const std::string& caller, CallGraph& graph);
    };

    class CallGraphPrinter {
    public:
        static std::string toDot(const CallGraph& graph);
    };
}