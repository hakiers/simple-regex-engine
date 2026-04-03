#include <cassert>
#include <iostream>
#include <vector>
#include <variant>
#include <string>
#include "Engine/RegexEngine.hpp"


void test1(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("a*b"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    std::string normalized;
    for (const auto& token : vec){
       normalized.push_back(token.value);
    }

    assert(normalized == "a*b.");
    std::cout << "Test 1 passed!\n";
}


void test2(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("a*bc"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    std::string normalized;
    for (const auto& token : vec){
       normalized.push_back(token.value);
    }

    assert(normalized == "a*b.c.");
    std::cout << "Test 2 passed!\n";
}

void test3(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("abc"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    std::string normalized;
    for (const auto& token : vec){
       normalized.push_back(token.value);
    }

    assert(normalized == "ab.c.");
    std::cout << "Test 3 passed!\n";
}

void test4(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("ab|c"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    std::string normalized;
    for (const auto& token : vec){
       normalized.push_back(token.value);
    }

    assert(normalized == "ab.c|");
    std::cout << "Test 4 passed!\n";
}

void test5(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("(abc)*"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    std::string normalized;
    for (const auto& token : vec){
       normalized.push_back(token.value);
    }

    assert(normalized == "ab.c.*");
    std::cout << "Test 5 passed!\n";
}

void test6(){
    regex::parser::ONPParser parser;
    auto result = parser.parse(regex::parser::ParserUtils::normalize("((a|b)c)*"));

    auto& vec = std::get<std::vector<regex::token::ONPToken>>(result);

    std::string normalized;
    for (const auto& token : vec){
       normalized.push_back(token.value);
    }

    assert(normalized == "ab|c.*");

    std::cout << "Test 6 passed!\n";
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