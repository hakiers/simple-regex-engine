#ifndef STATE_HPP
#define STATE_HPP
#include <unordered_map>
#include <vector>
#include <memory>

namespace regex::nfa{    

struct State{
    std::unordered_map<char, std::vector<std::weak_ptr<State>>> transition;

    void add_transition(char value, std::shared_ptr<State> state){
        transition[value].push_back(state);
    }
};
}
#endif