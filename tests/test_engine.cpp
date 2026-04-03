#include <cassert>
#include <iostream>
#include "Engine/RegexEngine.hpp"

int main(){
    regex::RegexEngine engine("a*b");

    assert(engine.is_member("b") == true);
    assert(engine.is_member("ab") == true);
    assert(engine.is_member("aaab") == true);
    assert(engine.is_member("a") == false);

    std::cout << "All tests passed!\n";
}