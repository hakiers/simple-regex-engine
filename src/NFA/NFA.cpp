#include "NFA/NFA.hpp"
#include <stack>

namespace regex::nfa{

bool NFA::is_in_alpabet(const char& c){
    return alphabet.find(c) != alphabet.end();
}

bool NFA::is_start(const std::shared_ptr<State> &node){
    return starts.find(node) != starts.end();
}

bool NFA::is_final(const std::shared_ptr<State> &node){
    return finals.find(node) != finals.end();
}

const starts_set NFA::get_starts_states(){
    return starts;
}

const finals_set NFA::get_finals_states(){
    return finals;
}

const states_set NFA::get_states(){
    return states;
}

states_set NFA::epsilon_clousure(const states_set& states){
    states_set clousure = states;

    std::stack<std::shared_ptr<State>> stack;
    for(const auto &u : states) stack.push(u);

    while(stack.size()){
        auto current = std::move(stack.top()); stack.pop();

        auto it = current->transition.find(types::EPSILON);
        if(it == current->transition.end()) continue;
        
        for(const auto &u : it->second){
            auto locked_u = u.lock();
            if(!locked_u) continue;
            if(clousure.insert(locked_u).second){
                stack.push(locked_u);
            }
        }
    }

    return clousure;
}


}