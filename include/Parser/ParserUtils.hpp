#ifndef PARSERUTILS_HPP
#define PARSERUTILS_HPP
#include "Types/RegexTypes.hpp"
#include <string>

namespace regex::parser{

class ParserUtils{
public:
    static std::string normalize(std::string_view);

    static bool is_valid(std::string_view);
    static bool is_char(const char&);
    static bool is_star(const char&);
    static bool is_concat(const char&);
    static bool is_union(const char&);
    static bool is_lparen(const char&);
    static bool is_rparen(const char&);
    static bool is_operator(const char&);

    static unsigned int priority(const char&);
    static types::Operator get_operator(const char &);
};

}

#endif