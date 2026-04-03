#include "Engine/RegexEngine.hpp"
#include "NFA/NFA.hpp"


namespace regex{

bool RegexEngine::is_member(std::string_view word){
    //check if each letter from word are in NFA alphabet 
    for(auto &u : word){
        if(!automa.is_in_alpabet(u)) return false;
    }

    nfa::states_set S[2];

    S[0] = nfa::NFA::epsilon_clousure(automa.get_starts_states());

    for(auto &u : word){

        for(auto &v : S[0]){
            auto it = v->transition.find(u);
            if(it == v->transition.end()) continue;
            S[1].insert(it->second.begin(), it->second.end());
        }

        S[0] = nfa::NFA::epsilon_clousure(S[1]);
        S[1].clear();
    }

    for(auto &u : S[0]){
        if(automa.is_final(u)) return true;
    }

    return false;
}


}