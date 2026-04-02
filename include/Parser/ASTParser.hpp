#ifndef ASTPARSER_HPP
#define ASTPARSER_HPP
#include "Parser/IRegexParser.hpp"
#include "AST/AST.hpp"

namespace regex::parser{

class ASTParser : public IRegexParser{
public:
    Type parse(std::string_view) override;
};

}

#endif
