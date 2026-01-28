#include "CallGraph.h"
#include <sstream>

namespace ast {

std::string CallGraphPrinter::toDot(const CallGraph& graph) {
    std::stringstream ss;
    ss << "digraph GlobalCallGraph {\n";
    ss << "  rankdir=LR;\n";
    ss << "  node [fontname=\"Courier\", shape=box, style=\"filled,rounded\", fillcolor=\"#f9f9f9\"];\n";
    ss << "  edge [color=\"#444444\", arrowhead=vee];\n";

    std::map<std::string, std::vector<std::string>> fileGroups;
    for (auto const& [name, sub] : graph.subprogramCollection) {
        fileGroups[sub->sourcePath].push_back(name);
    }

    int clusterId = 0;
    for (auto const& [path, funcs] : fileGroups) {
        ss << "  subgraph cluster_" << clusterId++ << " {\n";
        ss << "    label=\"" << path << "\";\n";
        ss << "    color=\"#2c3e50\";\n";
        ss << "    style=dashed;\n";
        for (const auto& fName : funcs) {
            ss << "    \"" << fName << "\";\n";
        }
        ss << "  }\n";
    }

    for (auto const& [caller, callees] : graph.edgeCollection) {
        for (const auto& callee : callees) {
            ss << "  \"" << caller << "\" -> \"" << callee << "\";\n";
        }
    }

    ss << "}\n";
    return ss.str();
}

}