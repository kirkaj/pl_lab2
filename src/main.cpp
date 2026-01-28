#include <antlr4-runtime.h>
#include "practicumGrammarLexer.h"
#include "practicumGrammarParser.h"
#include "ASTBuilder.h"
#include "ASTPrinter.h"
#include "ControlFlowGraphPrinter.h"
#include "ControlFlowGraphBuilder.h"
#include "CallGraph.h"
#include "utility.h"
#include <iostream>

class ErrorCollector : public antlr4::BaseErrorListener
{
public:
    std::vector<std::string> errors;

    void syntaxError(antlr4::Recognizer *recognizer, antlr4::Token *offendingSymbol,
                     size_t line, size_t charPositionInLine,
                     const std::string &msg, std::exception_ptr e) override
    {
        std::stringstream ss;
        ss << "Line " << line << ":" << charPositionInLine << " - " << msg;
        errors.push_back(ss.str());
    }

    bool hasErrors() const
    {
        return !errors.empty();
    }

    void clear()
    {
        errors.clear();
    }
};
std::string getOutputDotName(std::string inputName, std::string postfix)
{
    size_t lastDot = inputName.find_last_of(".");
    if (lastDot != std::string::npos)
    {
        std::string outputName = inputName.substr(0, lastDot)+postfix+".dot";
        return outputName;

    }
    return inputName+".dot";
};

int main(int argc, char *argv[])
{
    std::string command = argv[1];
    if (command == "-cfg")
    {
        auto globalCallGraph=std::make_shared<ast::CallGraph>();
        for (int i = 2; i < argc; i++)
        {
            std::string inputFileStr = argv[i];
            std::cout << inputFileStr << std::endl;
            ErrorCollector errorCollector;
            std::string code = utility::readFile(inputFileStr, errorCollector.errors);
            if (errorCollector.hasErrors())
            {
                for (const auto &err : errorCollector.errors)
                    std::cout << err << std::endl;
                continue;
            }
            auto subprogram=std::make_shared<ast::Subprogram>(inputFileStr);

            antlr4::ANTLRInputStream input(code);
            practicumGrammarLexer lexer(&input);
            antlr4::CommonTokenStream tokens(&lexer);
            practicumGrammarParser parser(&tokens);

            lexer.removeErrorListeners();
            lexer.addErrorListener(&errorCollector);
            parser.removeErrorListeners();
            parser.addErrorListener(&errorCollector);

            practicumGrammarParser::SourceContext *tree = parser.source();

            if (errorCollector.hasErrors())
            {
                std::cout << "Parsing failed with " << errorCollector.errors.size() << " errors:" << std::endl;
                for (const auto &err : errorCollector.errors)
                {
                    std::cout << err << std::endl;
                }
            }

            ASTBuilder builder;
            try
            {
                std::any astAny = builder.visitSource(tree);

                if (!astAny.has_value())
                {
                    std::cout << "Error: AST Construction returned empty result." << std::endl;
                    continue;
                }

                auto sourceFile = std::any_cast<std::shared_ptr<ast::SourceFile>>(astAny);
                
                ControlFlowGraphBuilder graphBuilder;
                ControlFlowGraphPrinter graphPrinter;
                for (auto& functionDef : sourceFile->functions) {
                auto cfg = graphBuilder.build(functionDef);
                std::string cfgOutput = graphPrinter.print(cfg);

                subprogram->set(functionDef,cfg);

                std::string outputFileStr=getOutputDotName(functionDef->name,"_cfg");
                utility::writeFile(outputFileStr, cfgOutput);
                globalCallGraph->addSubprogram(subprogram);

                if (errorCollector.hasErrors())
                {
                    for (const auto &err : errorCollector.errors)
                        std::cout << err << std::endl;
                }
                else
                {
                    std::cout << "cfg generated successfully to " << outputFileStr << std::endl;
                }
            }
            }
            catch (const std::bad_any_cast &e)
            {
                std::cout << "Builder Error: Failed to cast AST root (internal builder error)." << std::endl;
            }
            catch (const std::exception &e)
            {
                std::cout << "Builder Error: " << e.what() << std::endl;
            }
        }
        ast::CallGraphBuilder callGraphBuilder;
        ast::CallGraphPrinter callGraphPrinter;
        callGraphBuilder.build(globalCallGraph);
        std::string callGraphDotStr=callGraphPrinter.toDot(*globalCallGraph);

        utility::writeFile(getOutputDotName("callgraph","_callg"), callGraphDotStr);

    }
    else
    {
        std::cout << "Unknown command: " << command << std::endl;
        std::string dummy;
        std::getline(std::cin, dummy);
    }
    return 0;
}