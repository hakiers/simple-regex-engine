#include <cassert>
#include <iostream>
#include "Engine/RegexEngine.hpp"

int main(){
    
    assert(regex::parser::ParserUtils::normalize("a") == "a");
    assert(regex::parser::ParserUtils::normalize("ab") == "a.b");
    assert(regex::parser::ParserUtils::normalize("a|b") == "a|b");
    assert(regex::parser::ParserUtils::normalize("a*") == "a*");
    assert(regex::parser::ParserUtils::normalize("a*b") == "a*.b");
    assert(regex::parser::ParserUtils::normalize("(a|b)*c*") == "(a|b)*.c*");
    assert(regex::parser::ParserUtils::normalize("((a|b)*c*)ca*|(x|b)*") == "((a|b)*.c*).c.a*|(x|b)*");
    
    std::cout << "All tests passed!\n";
}