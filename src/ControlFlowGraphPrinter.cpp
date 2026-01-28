#include "ControlFlowGraphPrinter.h"
#include <iostream>
#include <sstream>
#include <map>
#include <vector>
#include <variant>

std::string ControlFlowGraphPrinter::typeToString(const ast::Type& type) const {
    std::string result;

    // 1. Map the Enum to its string representation
    switch (type.kind) {
        case ast::BuiltinTypeKind::Bool:   result = "bool";   break;
        case ast::BuiltinTypeKind::Byte:   result = "byte";   break;
        case ast::BuiltinTypeKind::Uint:   result = "uint";   break;
        case ast::BuiltinTypeKind::Int:    result = "int";    break;
        case ast::BuiltinTypeKind::Ulong:  result = "ulong";  break;
        case ast::BuiltinTypeKind::Long:   result = "long";   break;
        case ast::BuiltinTypeKind::Char:   result = "char";   break;
        case ast::BuiltinTypeKind::String: result = "string"; break;
        case ast::BuiltinTypeKind::Custom: result = type.customName; break;
        default: result = "unknown"; break;
    }

    // 2. Handle array dimensions (e.g., result[dim])
    for (int i = 0; i < type.arrayDimensions; ++i) {
        result += "[]";
    }

    return result;
}


std::string ControlFlowGraphPrinter::sanitizeString(const std::string& input) const {
    std::string result;
    // for (char c : input) {
    //     switch (c) {
    //         case '\n': result += "\\\\n"; break; 
    //         case '\r': result += "\\\\r"; break; 
    //         case '\t': result += "\\\\t"; break; 
    //         case '\"': result += "\\\"";   break; 
    //         case '\\': result += "\\\\";   break; 
    //         default:   result += c;        break;
    //     }
    // }

    return input;
}

std::string ControlFlowGraphPrinter::statementToString(const ast::Statement* stmt) const {
    if (!stmt) return "";

    // 1. Unwrap ExpressionStatement immediately
    if (auto* exprStmt = dynamic_cast<const ast::ExpressionStatement*>(stmt)) {
        return expressionToString(exprStmt->expr.get());
    }

    if (auto* ifStmt = dynamic_cast<const ast::IfStatement*>(stmt)) {
        return "if " + expressionToString(ifStmt->condition.get());
    }

    if (auto* whileStmt = dynamic_cast<const ast::WhileStatement*>(stmt)) {
        return "while " + expressionToString(whileStmt->condition.get());
    }

    if (auto* doStmt = dynamic_cast<const ast::DoLoopStatement*>(stmt)) {
        std::string type = doStmt->isUntil ? "until " : "while ";
        return "loop " + type + expressionToString(doStmt->condition.get());
    }

    if (dynamic_cast<const ast::BreakStatement*>(stmt)) return "break";

    if (auto* var = dynamic_cast<const ast::VarDeclaration*>(stmt)) {
        std::string res = "dim ";
        for (size_t i = 0; i < var->names.size(); ++i) {
            res += var->names[i] + (i < var->names.size() - 1 ? ", " : "");
        }
        return res + " as " + typeToString(*var->type);
    }

    return "stmt";
}

std::string ControlFlowGraphPrinter::expressionToString(const ast::Expression* expr) const {
    if (!expr) return "";

    if (auto* call = dynamic_cast<const ast::CallExpression*>(expr)) {
        std::string argStr;
        for (size_t i = 0; i < call->arguments.size(); ++i) {
            const ast::Expression* argPtr = call->arguments[i].get();        
            
            if (auto* lit = dynamic_cast<const ast::LiteralExpression*>(argPtr)) {
                if (std::holds_alternative<long long>(lit->value)) {
                    argStr += "int(" + std::to_string(std::get<long long>(lit->value)) + ")";
                }
                else if (std::holds_alternative<bool>(lit->value)) {
                    argStr += "bool(" + std::string(std::get<bool>(lit->value) ? "true" : "false") + ")";
                }
                else if (std::holds_alternative<std::string>(lit->value)) {
                    argStr += "string(" + sanitizeString(std::get<std::string>(lit->value)) + ")";
                }
            } else {
                argStr += expressionToString(argPtr);
            }

            if (i < call->arguments.size() - 1) argStr += ",";
        }

        std::string calleeName = expressionToString(call->callee.get());
        return "call("+calleeName + "(" + argStr + ")"+")";
    }

    if (auto* lit = dynamic_cast<const ast::LiteralExpression*>(expr)) {
        if (std::holds_alternative<long long>(lit->value))
            return std::to_string(std::get<long long>(lit->value));
        if (std::holds_alternative<bool>(lit->value)) 
            return std::get<bool>(lit->value) ? "true" : "false";
        if (std::holds_alternative<std::string>(lit->value)) 
            return sanitizeString(std::get<std::string>(lit->value));
    }

    if (auto* var = dynamic_cast<const ast::VarRefExpression*>(expr)) {
        return var->name;
    }

    if (auto* bin = dynamic_cast<const ast::BinaryExpression*>(expr)) {
        return expressionToString(bin->left.get()) + " " + 
               getBinaryOpString(bin->op) + " " + 
               expressionToString(bin->right.get());
    }

    if (auto* assign = dynamic_cast<const ast::AssignmentExpression*>(expr)) {
        return assign->identifier + " = " + expressionToString(assign->value.get());
    }
    
    return "expr";
}

std::string ControlFlowGraphPrinter::getBinaryOpString(ast::BinaryOp op) const {
    switch (op) {
        case ast::BinaryOp::Add: return "+";
        case ast::BinaryOp::Sub: return "-";
        case ast::BinaryOp::Mul: return "*";
        case ast::BinaryOp::Div: return "/";
        case ast::BinaryOp::Eq:  return "==";
        case ast::BinaryOp::Ge:  return ">=";
        case ast::BinaryOp::Le:  return "<=";
        case ast::BinaryOp::Lt:  return "<";
        case ast::BinaryOp::Gt:  return ">";
        default: return "?";
    }
}

std::string ControlFlowGraphPrinter::basicBlockContentToString(const BasicBlockNode* block) const {
    if (!block) return "";
    std::stringstream ss;
    ss << "Block " << block->ID << "\\l"; // \l is left-aligned newline

    if (block->statements && !block->statements->statements.empty()) {
        for (const auto& stmt : block->statements->statements) {
            std::string stmtStr = statementToString(stmt.get());            
            while (!stmtStr.empty() && (stmtStr.back() == ' ' || stmtStr.back() == '\n' || stmtStr.back() == '\r')) {
                stmtStr.pop_back();
            }

            if (stmtStr.empty()) continue;
            for (char c : stmtStr) {
                if (c == '\"') ss << "\\\"";
                else if (c == '\\') ss << "\\\\";
                else ss << c;
            }
            ss << "\\l"; 
        }
    } else {
        ss << "";
    }
    return ss.str();
}

std::string ControlFlowGraphPrinter::print(const std::shared_ptr<ControlFlowGraph>& cfg) const {
    if (!cfg || !cfg->getEntryBlock()) return "digraph G { \"Empty\" }";

    std::stringstream dot;
    dot << "digraph CFG {\n";
    dot << "  node [shape=box, style=\"filled, rounded\", fontname=\"Courier\", width=0, margin=0.1,fontsize=8];\n";

    std::map<int, bool> visited;
    std::vector<std::shared_ptr<BasicBlockNode>> queue;
    
    auto entry = cfg->getEntryBlock();
    queue.push_back(entry);
    visited[entry->ID] = true;

    size_t head = 0;
    while(head < queue.size()) {
        auto current = queue[head++];

        dot << "  BB" << current->ID << " [label=\"" << basicBlockContentToString(current.get()) << "\"];\n";

        if (current->nextDefault) {
            dot << "  BB" << current->ID << " -> BB" << current->nextDefault->ID << " [label=\"next\"];\n";
            if (visited.find(current->nextDefault->ID) == visited.end()) {
                visited[current->nextDefault->ID] = true;
                queue.push_back(current->nextDefault);
            }
        }

        if (current->nextConditional) {
            dot << "  BB" << current->ID << " -> BB" << current->nextConditional->ID << " [color=black, label=\"cond\"];\n";
            if (visited.find(current->nextConditional->ID) == visited.end()) {
                visited[current->nextConditional->ID] = true;
                queue.push_back(current->nextConditional);
            }
        }
    }

    dot << "}\n";
    return dot.str();
}