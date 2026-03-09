#include "tr_utils.hpp"
#include <vector>
#include <algorithm>

// Returns longest common prefix of strings `s1` and `s2`.
std::wstring longest_common_prefix(const std::wstring& s1, const std::wstring& s2)
{
    std::wstring prefix = L"";
    for(int i = 0; i < s1.size() && i < s2.size(); i++) {
        if(s1[i] != s2[i]) break;
        
        prefix += s1[i];
    }

    return prefix;
}

// Removes `s1` from `s2`.
// If `s1` is not a prefix of `s2` then empty string is returned.
std::wstring remove_prefix(const std::wstring& s1, const std::wstring& s2)
{
    if(s1 == L"") return s2;
    if(s1[0] != s2[0]) return L"";
    // ???
    if(s1.size() > s2.size()) return L"";

    int i;
    for(i = 0; i < s1.size(); i++) {
        if(s1[i] != s2[i]) break;
    }

    return s2.substr(i);
}

// Calculates common prefix of all the `state`'s outputs, removes it from them and returns it. 
std::wstring pull_common_prefix(State* state)
{
    std::vector<std::wstring> outputs;
    for(auto& iter : state->output) {
        outputs.push_back(iter.second);
    }
    if(final(state))
        outputs.push_back(state_output(state));

    std::sort(outputs.begin(), outputs.end());

    std::wstring min_output = outputs[0];
    std::wstring max_output = outputs[outputs.size()-1];
    
    std::wstring common_prefix = longest_common_prefix(min_output, max_output);
    for(auto& iter : state->output) {
        state->output[iter.first] = remove_prefix(common_prefix, state->output[iter.first]);
    }

    if(final(state)) {
        set_state_output(state, remove_prefix(common_prefix, state_output(state)));
    }

    return common_prefix;
}

void transducer_size(const transducer& dict, unsigned int& states,
                                             unsigned int& transitions,
                                             unsigned int& final_states)
{
    states = dict.size();
    transitions = 0;
    final_states = 0;
    for(auto& iter : dict) {
        transitions += iter.second->transition.size();
        if(final(iter.second)) final_states += 1;
    }
}