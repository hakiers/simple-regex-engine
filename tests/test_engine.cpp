#include <cassert>
#include <iostream>
#include "Engine/RegexEngine.hpp"

void test_single_character(){
    regex::RegexEngine engine("b");

    assert(engine.is_member("b") == true);
    assert(engine.is_member("ab") == false);
    assert(engine.is_member("aaab") == false);
    assert(engine.is_member("a") == false);
    assert(engine.is_member("") == false);
    std::cout << "Test single character passed\n";
}

void test_concat_1(){
    regex::RegexEngine engine("ab");

    assert(engine.is_member("ab") == true);
    assert(engine.is_member("b") == false);
    assert(engine.is_member("aaab") == false);
    assert(engine.is_member("a") == false);
    assert(engine.is_member("ba") == false);
    assert(engine.is_member("") == false);
    std::cout << "Test concat 1 passed\n";
}

void test_concat_2(){
    regex::RegexEngine engine("(ab)c");

    assert(engine.is_member("abc") == true);
    assert(engine.is_member("b") == false);
    assert(engine.is_member("aaab") == false);
    assert(engine.is_member("a") == false);
    assert(engine.is_member("ba") == false);
    assert(engine.is_member("") == false);
    std::cout << "Test concat 2 passed\n";
}

void test_union_1(){
    regex::RegexEngine engine("a|b");

    assert(engine.is_member("b") == true);
    assert(engine.is_member("a") == true);
    assert(engine.is_member("ab") == false);
    assert(engine.is_member("aaab") == false);
    assert(engine.is_member("ba") == false);
     assert(engine.is_member("") == false);
    std::cout << "Test union 1 passed\n";
}

void test_union_2(){
    regex::RegexEngine engine("(a|b)|(c|d)");

    assert(engine.is_member("a") == true);
    assert(engine.is_member("b") == true);
    assert(engine.is_member("c") == true);
    assert(engine.is_member("d") == true);
    assert(engine.is_member("ab") == false);
    assert(engine.is_member("aaab") == false);
    assert(engine.is_member("bac") == false);
     assert(engine.is_member("") == false);
    std::cout << "Test union 2 passed\n";
}

void test_star_1(){
    regex::RegexEngine engine("a*");

    assert(engine.is_member("") == true);
    assert(engine.is_member("a") == true);
    assert(engine.is_member("aa") == true);
    assert(engine.is_member("aaa") == true);
    assert(engine.is_member("aaab") == false);
    std::cout << "Test star 1 passed\n";

}

void test_star_2(){
    regex::RegexEngine engine("(abc)*");

    assert(engine.is_member("") == true);
    assert(engine.is_member("abc") == true);
    assert(engine.is_member("abcabc") == true);
    assert(engine.is_member("abcabcabc") == true);
    assert(engine.is_member("abcab") == false);
    std::cout << "Test star 2 passed\n";

}

void test_expression_1(){
    regex::RegexEngine engine("a*b");

    assert(engine.is_member("b") == true);
    assert(engine.is_member("ab") == true);
    assert(engine.is_member("aab") == true);
    assert(engine.is_member("aaab") == true);
    assert(engine.is_member("aaa") == false);
    std::cout << "Test expression 1 passed\n";
}

void test_expression_2(){
    regex::RegexEngine engine("a*(b|c)");

    assert(engine.is_member("b") == true);
    assert(engine.is_member("c") == true);
    assert(engine.is_member("ab") == true);
    assert(engine.is_member("ac") == true);
    assert(engine.is_member("aab") == true);
    assert(engine.is_member("aac") == true);
    assert(engine.is_member("aaab") == true);
    assert(engine.is_member("aaac") == true);
    assert(engine.is_member("aaa") == false);
    std::cout << "Test expression 2 passed\n";
}

int main(){
    
    test_single_character();

    test_concat_1();
    test_concat_2();

    test_union_1();
    test_union_2();

    test_star_1();
    test_star_2();

    test_expression_1();
    test_expression_2();

    std::cout << "All tests passed!\n";
}