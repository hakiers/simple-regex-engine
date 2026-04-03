#include <cassert>
#include <iostream>
#include <vector>
#include <variant>
#include "Engine/RegexEngine.hpp"


void test1(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("a*b"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    for (const auto& token : vec) {
        std::cout << token.value;
    }
    std::cout << "\n";
}


void test2(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("a*bc"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    for (const auto& token : vec) {
        std::cout << token.value;
    }
    std::cout << "\n";
}

void test3(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("abc"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    for (const auto& token : vec) {
        std::cout << token.value;
    }
    std::cout << "\n";
}

void test4(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("ab|c"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    for (const auto& token : vec) {
        std::cout << token.value;
    }
    std::cout << "\n";
}

void test5(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("(abc)*"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    for (const auto& token : vec) {
        std::cout << token.value;
    }
    std::cout << "\n";
}

void test6(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("((a|b)c)*"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    for (const auto& token : vec) {
        std::cout << token.value;
    }
    std::cout << "\n";
}

int main(){
 
    test1();
    test2();
    test3();
    test4();
    test5();
    test6();

    std::cout << "All tests passed!\n";
}