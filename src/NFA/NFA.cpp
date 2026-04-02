#include "NFA/NFA.hpp"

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

const std::unordered_set<std::shared_ptr<State>> NFA::get_states(){
    return states;
}

const std::unordered_set<std::shared_ptr<State>> NFA::get_starts_states(){
    return starts;
}

const std::unordered_set<std::shared_ptr<State>> NFA::get_finals_states(){
    return finals;
}

}