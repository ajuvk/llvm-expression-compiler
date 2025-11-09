#include "CodeGen.h"
#include "Parser.h"
#include "Sema.h"

#include "llvm/Support/CommandLine.h"
#include "llvm/Support/InitLLVM.h"
#include "llvm/Support/raw_ostream.h"
#include<string>

static llvm::cl::opt<std::string> Input{
                    llvm::cl::Positional,
                    llvm::cl::desc("<input expression>"),
                    llvm::cl::init("")};

int main(int argc, const char** argv){
    llvm::InitLLVM X(argc, argv);
    llvm::cl::ParseCommandLineOptions(argc, argv, "calc- the expression compiler\n");

    Lexer Lex(Input);
    Parser parser(Lex);
    AST* Tree = parser.parse();
    if (!Tree || parser.hasError()){
        llvm::errs()<<"syntax error occured";
    }
    Sema Semantic;
    if (Semantic.semantic(Tree)){
        llvm::errs() <<"Semantic errors occured\n";
    }

    CodeGen CodeGenerator;
    CodeGenerator.compile(Tree);
    return 0;
}