#ifndef IREGEXPARSER_HPP
#define IREGEXPARSER_HPP
#include "ONP/Token.hpp"
#include "AST/AST.hpp"
#include <string>
#include <variant>
#include <vector>
#include <memory>

namespace regex::parser{

enum class ParserType{
    AST,
    ONP
};

using Type = std::variant<
    std::vector<token::ONPToken>,
    std::shared_ptr<ast::ASTNode>
>;

class IRegexParser{
    public:
        virtual ~IRegexParser() = default;
        virtual Type parse(std::string_view) = 0;
};

}

#endif