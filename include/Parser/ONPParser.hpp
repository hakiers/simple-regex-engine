#ifndef ONPPARSER_HPP
#define ONPPARSER_HPP
#include "Parser/IRegexParser.hpp"
#include "ONP/Token.hpp"
#include <vector>

namespace regex::parser{

class ONPParser : public IRegexParser{
public:
    Type parse(std::string_view) override;
};

}

#endif