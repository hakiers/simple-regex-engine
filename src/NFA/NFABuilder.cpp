#include "NFA/NFABuilder.hpp"
#include "AST/AST.hpp"
#include "Types/RegexTypes.hpp"
#include <stack>

namespace regex::nfa{

NFA NFABuilder::build(std::shared_ptr<ast::ASTNode> node){
    switch (node->type){
    case types::Operator::CHAR: return make_one_transition_nfa(node->value);
    case types::Operator::UNION: return unite(build(node->left), build(node->right));
    case types::Operator::CONCAT: return concat(build(node->left), build(node->right));
    case types::Operator::STAR: return star(build(node->left));
    default:
        break;
    }
    return NFA();
}

NFA NFABuilder::build(std::vector<token::ONPToken> tokens){
    std::stack<NFA> S;
    for(const auto &u : tokens){
        switch (u.type)
        {
        case types::Operator::CHAR: {
            S.emplace(make_one_transition_nfa(u.value));
            break;
        }
        case types::Operator::STAR: {
            auto a = std::move(S.top()); S.pop();
            S.emplace(star(std::move(a)));
            break;
        }
        case types::Operator::CONCAT: {
            auto a = std::move(S.top()); S.pop();
            auto b = std::move(S.top()); S.pop();
            S.emplace(concat(std::move(b), std::move(a)));
            break;
        }
        case types::Operator::UNION: {
            auto a = std::move(S.top()); S.pop();
            auto b = std::move(S.top()); S.pop();
            S.emplace(unite(std::move(a), std::move(b)));
            break;
        }
        default:
            break;
        }
    }

    auto builded_nfa = std::move(S.top()); S.pop();
    
    return builded_nfa;
}

NFA NFABuilder::make_one_transition_nfa(char value){
    std::shared_ptr<State> s_1 = std::make_shared<State>();
    std::shared_ptr<State> s_2 = std::make_shared<State>();

    s_1->add_transition(value, s_2);

    return NFA({s_1, s_2}, {value}, {s_1}, {s_2});
}

states_set NFABuilder::union_states(states_set &&A, states_set &&B){
    if(A.size() < B.size()) std::swap(A, B);
    A.merge(B);
    return std::move(A);
}

alphabet_set NFABuilder::union_alphabet(alphabet_set &&A, alphabet_set &&B){
    if(A.size() < B.size()) std::swap(A, B);
    A.merge(B);
    return std::move(A);
}

// s -> NFA A -> NFA B -> f
NFA NFABuilder::concat(NFA &&A, NFA &&B){
    NFA result;

    result.states = union_states(std::move(A.states), std::move(B.states));
    result.alphabet = union_alphabet(std::move(A.alphabet), std::move(B.alphabet));
    
    for(const auto &a_final : A.finals){
        for(const auto &b_start : B.starts){
            a_final->add_transition(types::EPSILON, b_start);
        }
    }                    

    result.starts = std::move(A.starts);
    result.finals = std::move(B.finals);

    return result; 
}

//  /-> NFA A \ 
// s           f
//  \-> NFA B /
NFA NFABuilder::unite(NFA &&A, NFA &&B){
    NFA result;

    result.states = union_states(std::move(A.states), std::move(B.states));
    result.alphabet = union_alphabet(std::move(A.alphabet), std::move(B.alphabet));

    auto new_start = std::make_shared<State>();
    result.starts.insert(new_start);
    result.states.insert(new_start);
    //attach "result" new_start state to A and B start states
    for(const auto &a_start : A.starts){
        new_start->add_transition(types::EPSILON, a_start);
    }
    for(const auto &b_start : B.starts){
        new_start->add_transition(types::EPSILON, b_start);
    }
    
    auto new_final = std::make_shared<State>();
    result.finals.insert(new_final);
    result.states.insert(new_final);
    //atach A and B final states to "result" final state
    for(const auto &a_final : A.finals){
        a_final->add_transition(types::EPSILON, new_final);
    }
    for(const auto &b_final : B.finals){
        b_final->add_transition(types::EPSILON, new_final);
    }

    return result;
}


//     NFA A
//    /     \ 
//    \     /
//      s/f
NFA NFABuilder::star(NFA &&A){
    NFA result;

    result.states = std::move(A.states);
    result.alphabet = std::move(A.alphabet);

    auto new_start = std::make_shared<State>();
    result.starts.insert(new_start);
    result.states.insert(new_start);
    //attach "result" new_start state to A start states
    for(const auto &a_start : A.starts){
        new_start->add_transition(types::EPSILON, a_start);
    }

    auto new_final = new_start;
    result.finals.insert(new_final);
    //attach A final states to "result" new_final state
    for(const auto &a_final : A.finals){
        a_final->add_transition(types::EPSILON, new_final);
    }

    return result;
}

}