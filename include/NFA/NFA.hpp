#ifndef NFA_HPP
#define NFA_HPP
#include "NFA/State.hpp"
#include "Types/RegexTypes.hpp"
#include <memory>
#include <vector>
#include <unordered_set>


namespace regex::nfa{

//NFA A = (Q, Σ, δ, S, F)
//Q set of states 
//Σ alphabet
//δ state transition function 
//S set of started states
//F set of finals states
using states_set = std::unordered_set<std::shared_ptr<State>>;
using alphabet_set = std::unordered_set<char>;
using starts_set = std::unordered_set<std::shared_ptr<State>>;
using finals_set = std::unordered_set<std::shared_ptr<State>>;

class NFA{
private:
    states_set states; //Q
    alphabet_set alphabet; //Σ
    starts_set starts; //S
    finals_set finals; //F
public:
    NFA() = default;

    NFA(const states_set& states,
        const alphabet_set& alphabet,
        const starts_set& starts,
        const finals_set& finals)
        : states(states), alphabet(alphabet), starts(starts), finals(finals) {}

    
    bool is_in_alpabet(const char&);
    bool is_start(const std::shared_ptr<State> &);
    bool is_final(const std::shared_ptr<State> &);
    const std::unordered_set<std::shared_ptr<State>> get_states();
    const std::unordered_set<std::shared_ptr<State>> get_starts_states(); 
    const std::unordered_set<std::shared_ptr<State>> get_finals_states(); 


    friend class NFABuilder;
};

}

#endif