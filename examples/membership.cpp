#include <iostream>
#include "Engine/RegexEngine.hpp"

int main(){
    
    regex::RegexEngine engine("a*b");
    std::cout << engine.is_member("aaab") << "\n"; //true
    std::cout << engine.is_member("aaabb") << "\n"; //false
    std::cout << engine.is_member("b") << "\n"; //true

    regex::RegexEngine engine2("(a|b)*");
    std::cout << engine2.is_member("") << "\n"; //true
    std::cout << engine2.is_member("bababa") << "\n"; //true
    std::cout << engine2.is_member("bac") << "\n"; //false

}