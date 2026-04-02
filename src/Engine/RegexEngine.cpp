#include "Engine/RegexEngine.hpp"
#include "NFA/NFA.hpp"


namespace regex{

bool RegexEngine::is_member(std::string_view word){
    //check if each letter from word are in NFA alphabet 
    for(auto &u : word){
        if(!automa.is_in_alpabet(u)) return false;
    }

    nfa::states_set S[2];

    S[0] = automa.get_starts_states();

    for(auto &u : word){

        for(auto &v : S[0]){
            auto &nbr_set = v->transition[u];
            S[1].insert(nbr_set.begin(), nbr_set.end());
        }

        S[0].clear();
        swap(S[0], S[1]);
    }

    for(auto &u : S[0]){
        if(automa.is_final(u)) return true;
    }

    return false;
}


}