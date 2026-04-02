#ifndef AST_HPP
#define AST_HPP
#include "Types/RegexTypes.hpp"
#include <memory>

namespace regex::ast{

struct ASTNode{
    enum types::Operator type;
    char value;

    std::shared_ptr<ASTNode> left; 
    std::shared_ptr<ASTNode> right;
};

}
#endif