#ifndef NFA_BUILDER_HPP
#define NFA_BUILDER_HPP
#include "NFA/NFA.hpp"
#include "AST/AST.hpp"
#include "ONP/Token.hpp"
#include <iterator>

namespace regex::nfa{

class NFABuilder{
public:
    static NFA build(std::shared_ptr<ast::ASTNode> node);
    static NFA build(std::vector<token::ONPToken> tokens);
    static NFA make_one_transition_nfa(char value);
private:
    static states_set union_states(states_set &&A, states_set &&B);
    static alphabet_set union_alphabet(alphabet_set &&A, alphabet_set &&B);
    
    static NFA concat(NFA &&A, NFA &&B);
    static NFA unite(NFA &&A, NFA &&B);
    static NFA star(NFA &&A);
};

}

#endif