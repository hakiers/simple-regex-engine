#ifndef REGEXTYPES_HPP
#define REGEXTYPES_HPP

namespace regex::types{
    
    constexpr char EPSILON = '\0'; 

    enum class Operator{
        CHAR,
        CONCAT,
        UNION,
        STAR,
        UNDEFINED
    };

}

#endif