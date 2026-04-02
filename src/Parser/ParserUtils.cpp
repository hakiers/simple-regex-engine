#include "Parser/ParserUtils.hpp"
#include "Types/RegexTypes.hpp"
#include <array>
#include <utility>

#define star '*'
#define concat '.' 
#define unite '|'
#define lparam '('
#define rparam ')'

namespace regex::parser{

bool ParserUtils::is_char(const char& c){
    if('a' <= c && c <= 'z') return true;
    else if('A' <= c && c <= 'Z') return true;
    return false;
}    

bool ParserUtils::is_star(const char &c){
    return c == star;
}

bool ParserUtils::is_concat(const char &c){
    return c == concat;
}

bool ParserUtils::is_union(const char &c){
    return c == unite;
}    

bool ParserUtils::is_lparen(const char &c){
    return c == lparam;
}

bool ParserUtils::is_rparen(const char &c){
    return c == rparam;
}

bool ParserUtils::is_operator(const char &c){
    return is_star(c) || is_concat(c) || is_union(c); 
}

unsigned int ParserUtils::priority(const char &c){
    switch (c)
    {
    case unite: return 1;
    case concat: return 2;
    case star: return 3;
    case lparam: return 4;
    case rparam: return 4;
    default:
        break;
    }
    return 0;
}


types::Operator ParserUtils::get_operator(const char &c){
    static const std::array<std::pair<bool(*)(const char&), types::Operator>, 4> mapper = {{
        {is_char, types::Operator::CHAR},
        {is_concat, types::Operator::CONCAT},
        {is_star, types::Operator::STAR},
        {is_union, types::Operator::UNION}
    }}; 

    for(auto &[func, oper] : mapper){
        if(func(c)) return oper;
    }

    return types::Operator::UNDEFINED;
}

std::string ParserUtils::normalize(std::string_view expression){
    std::string normalized;

    /*
        add concat symbol when previous atom is char or star or rparen
        and next atom is char or lparen 
    */
    char pr_atom = '\0';
    for(auto &u : expression){
        if((is_char(pr_atom) || is_star(pr_atom) || is_rparen(pr_atom)) 
            && (is_char(u) || is_lparen(u))){
                normalized.push_back(concat);
        }

        normalized.push_back(u);
        pr_atom = u;
    }
    
    return normalized;
}   

bool ParserUtils::is_valid(std::string_view expression){
    if(expression.empty()) return false;

    int parenthesis_balance = 0;
    
    for(auto &u : expression){
        //check if u it's a valid character 
        if(!(is_operator(u) | is_char(u) | is_lparen(u) | is_rparen(u))) return false;

        //check the paranthesis balance
        if(is_lparen(u)) ++parenthesis_balance;
        else if(is_rparen(u)) --parenthesis_balance;

        if(parenthesis_balance < 0) return false;
    }


    //again check the paranthesis balance
    if(parenthesis_balance != 0) return false;

    return true;
}

}