#ifndef TOKEN_HPP
#define TOKEN_HPP
#include "Types/RegexTypes.hpp"

namespace regex::token{

struct ONPToken{
    enum types::Operator type;
    char value;

    ONPToken(types::Operator t, char v) : type(t), value(v) {}
};

}

#endif