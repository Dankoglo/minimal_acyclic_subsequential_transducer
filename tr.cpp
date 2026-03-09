#include <iostream>
#include <fstream>

#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>

#include "tr.hpp"
#include "tr_utils.hpp"

#include <boost/container_hash/hash.hpp>

// Generates hash for the given state.
std::size_t hash_value(const State& state) {
    std::size_t hash1 = boost::hash<bool>()(state.is_final);
    std::size_t hash2 = boost::hash_range(state.transition.begin(), state.transition.end());
    std::size_t hash3 = boost::hash_range(state.output.begin(), state.output.end());
    std::size_t hash4 = boost::hash_range(state.state_output.begin(), state.state_output.end());

    std::vector<std::size_t> hashes = { hash1, hash2, hash3, hash4 };

    return boost::hash_range(hashes.begin(), hashes.end());
}

// Return `true` if `state` is final state.
bool final(State* state) { return state->is_final; }
// Sets `state`'s `is_final` flag.
void set_final(State* state, bool final) { state->is_final = final; }

// Returns pointer to state which can be reached from `state` using transition labeled with `symbol`.
State* transition(State* state, wchar_t symbol) 
{
    if(state->transition.count(symbol) == 0)
        return nullptr;
    
    return state->transition[symbol];
}
// Creates transition from `from` to `to` labeled with `symbol`.
// Increments `to`'s `in_degree`.
void set_transition(State* from , wchar_t symbol, State* to) 
{
    to->in_degree++;
    from->transition[symbol] = to;
}
// Deletes transiton between `from` and `to` labeled with `symbol`.
// Decrements `to`'s `in_degree`.
void delete_transition(State* from, wchar_t symbol, State* to)
{
    to->in_degree--;
    //from->transition[symbol] = nullptr;
    from->transition.erase(symbol);
}

// Returns `state`'s output.
std::wstring state_output(State* state) 
{
    //if(final(state)) 
    return state->state_output; 
}
// Sets `output` as a output for `state`. 
void set_state_output(State* state, std::wstring output)
{
    state->state_output = output;
}

// Returns the output that can be produced by leaving `state` using transition labeled with `symbol`.
std::wstring output(State* state, wchar_t symbol)
{
    return state->output[symbol];
}
// Sets `output` as a output that can be produced by leaving `state` using transition labeled with `symbol`.
void set_output(State* state, wchar_t symbol, std::wstring output)
{
    state->output[symbol] = output;
}
// Deletes output that can be produced by leaving `state` using transition labeled with `symbol`.
void delete_output(State* state, wchar_t symbol)
{
    state->output.erase(symbol);
}

// Creates and returns deep copy of `state` without copying `in_degree` attribute.
// Copy's `in_degree` is `0`.
State* copy_state(State* state)
{
    if(state == nullptr) return nullptr;

    State* copy = new State;
    copy->is_final     = state->is_final;
    for(auto& iter : state->transition) {
        copy->transition[iter.first] = transition(state, iter.first);
    }
    copy->output       = state->output;
    copy->state_output = state->state_output;

    return copy;
}
// Resets `state`'s attributes.
void clear_state(State* state)
{
    // for(auto iter : state->transition)
    //     iter.second->in_degree--;
    state->transition.clear();
    state->in_degree = 0;
    state->output.clear();
    state->state_output = L"";
    state->is_final = false;
}
// Copies all the `state`'s attributes to `copy`
void replicate(State* copy, State* state)
{
    copy->is_final     = state->is_final;
    copy->in_degree    = state->in_degree;
    copy->transition   = state->transition;
    copy->output       = state->output;
    copy->state_output = state->state_output;
}

bool operator<(const State& s1, const State& s2)
{
    // Lemma 3.

    // "finality"
    if(s1.is_final != s2.is_final)
        return s1.is_final < s2.is_final;
    // state ouput
    if(s1.is_final && s1.state_output != s2.state_output)
        return s1.state_output < s2.state_output;

    // transitions
    if(s1.transition.size() != s2.transition.size())
        return s1.transition.size() < s2.transition.size();

    auto iter1 = s1.transition.begin();
    auto iter2 = s2.transition.begin();
    for(; iter1 != s1.transition.end(); iter1++, iter2++) {
        if(iter1->first != iter2->first)
            return iter1->first < iter2->first;

        if(iter1->second != iter2->second)
            return iter1->second < iter2->second;
    }

    // outputs
    if(s1.output.size() != s2.output.size())
        return s1.output.size() < s2.output.size();

    auto iter3 = s1.output.begin();
    auto iter4 = s2.output.begin();
    for(; iter3 != s1.output.end(); iter3++, iter4++) {
        if(iter3->first != iter4->first)
            return iter3->first < iter4->first;

        if(iter3->second != iter4->second)
            return iter3->second < iter4->second;
    }

    return false;
}
// Two states are equal iff their hashes are equal.
bool operator==(const State& s1, const State& s2)
{
    return hash_value(s1) == hash_value(s2);
}

// Returns pointer to state from `dict` which is equivalent to `state`.
// If there is no equivalent state to `state` in `dict` then `nullptr` is returned.
State* member(const transducer& dict, State* state)
{
    if(dict.count(*state) == 0)
        return nullptr;

    return dict.at(*state);
}
// Inserts `state` with `*state` key into `dict`.
void insert(transducer& dict, State* state)
{
    dict[*state] = state;
}
// Erases `state` from `dict`.
void erase(transducer& dict, State* state)
{
    dict.erase(*state);
}
// Returns pointer to state from `dict` which is equivalent to `state`.
// If there is no equivalent state to `state` in `dict` then deep copy of `state` is
// inserted into `dict` and returned as a result.
State* find_minimized(transducer& dict, State* state)
{
    State* equiv = member(dict, state);
    if(equiv == nullptr) {
        equiv = copy_state(state);
        insert(dict, equiv);
    }

    return equiv;
}

// Traverses transducer with `start` initial state using DFS alike way.
// Serializes transitions to the `out` stream.
// GraphViz notaion is used for serialization.
void traverse_transducer(State* start, std::map<State*, bool>& visited, std::wostream& out)
{
    if(final(start)) {
        out << "\"" << start << "\"" << " [peripheries=2]\n";
    }

    for(auto& iter : start->transition) {        
        out << "\"" << start << "\"" << " -> " << "\"" << iter.second << "\""
                << " [label=\"" << iter.first << ":" << start->output[iter.first] << "\"]\n";
        
        if(visited[iter.second]) continue;
        visited[iter.second] = true;
        
        traverse_transducer(iter.second, visited, out);
    }
}

// Serializes `dict` to the file named `filename` using GraphViz notation.
void dump_transducer(const transducer& dict, State* start, std::wostream& out)
{
    // CHANGE
    std::map<State*, bool> visited;

    out << "digraph {\n";
    traverse_transducer(start, visited, out);
    out << "}" << std::endl;
}

// Returns output produced by the transducer `dict` for given input `input`.
// If there is no output for `input` `"there is no such a word"` is returned.
std::wstring tr_output(const transducer& dict, State* initial_state, const std::wstring& input)
{
    std::wstring result = L"";

    State* ptr = initial_state;

    for(int i = 0; i < input.size(); i++) {
        if(transition(ptr, input[i]) == nullptr)
            return L"there is no such a word";

        result += output(ptr, input[i]);
        ptr = transition(ptr, input[i]);
    }

    if(!final(ptr)) return L"there is no such a word";

    return result + state_output(ptr);
}

// Build transducer from two-sided dictionary from `in`.
// Representation of the constructed transducer is stored in `dict`.
void build_transducer(transducer& dict, State** temp_states, std::wistream& in)
{
    // Gets input: <input_word> <output_word>
    std::vector<std::pair<std::wstring, std::wstring> > pairs;
    std::wstring first;
    std::wstring second;
    while(in >> first >> second) { pairs.push_back(std::make_pair(first, second)); }

    // Sorts pairs in lexicographical order.
    std::sort(pairs.begin(), pairs.end());

    std::wstring current_word;
    std::wstring current_output;
    std::wstring previous_word = L"";
    for(int i = 0; i < pairs.size(); i++) {
        current_word = pairs[i].first;
        current_output = pairs[i].second;

        int prefix_len = longest_common_prefix(current_word, previous_word).size();

        // Lemma 1, Lemma 2.
        for(int i = previous_word.size(); i > prefix_len; i--) {
            set_transition(temp_states[i-1], previous_word[i-1], 
                            find_minimized(dict, temp_states[i]));  
        }

        // Adding new suffix.
        for(int i = prefix_len + 1; i <= current_word.size(); i++) {
            clear_state(temp_states[i]);
            set_transition(temp_states[i-1], current_word[i-1], 
                            temp_states[i]);
            set_output(temp_states[i-1], current_word[i-1], L"");
        }

        set_final(temp_states[current_word.size()], true);
        set_state_output(temp_states[current_word.size()], L"");

        // Theorem 3.
        for(int i = 1; i <= prefix_len; i++) {
            std::wstring common_prefix = longest_common_prefix(output(temp_states[i-1], current_word[i-1]),
                                                                current_output);
            std::wstring word_suffix = remove_prefix(common_prefix, output(temp_states[i-1], current_word[i-1]));
            set_output(temp_states[i-1], current_word[i-1], common_prefix);

            for(auto& iter : temp_states[i]->transition) {
                set_output(temp_states[i], iter.first, word_suffix + output(temp_states[i], iter.first));
            }

            if(final(temp_states[i])) {
                set_state_output(temp_states[i], word_suffix + state_output(temp_states[i]));
            }

            current_output = remove_prefix(common_prefix, current_output);
        }

        // Theorem 3.
        set_output(temp_states[prefix_len], current_word[prefix_len], current_output);

        previous_word = current_word;
    }

    // Lemma 1, Lemma 2, Proposition 1.
    for(int i = previous_word.size(); i > 0; i--) {
        set_transition(temp_states[i-1], previous_word[i-1], 
                            find_minimized(dict, temp_states[i]));
    }

    // Add initial state to the transducer.
    find_minimized(dict, temp_states[0]);
}

void tr_insert_word(transducer& dict, State** temp_states, State*& initial_state,
                 std::wstring& current_word, std::wstring& current_output)
{
    State* state = initial_state;
    bool found_confluence = false;
    bool cloned = false;
    int i;
    // Make the transducer to be minimal except for current_word or its preffix.
    for(i = 0; i < current_word.size(); i++) {
        if(i > 0) {
            set_transition(temp_states[i-1], current_word[i-1], temp_states[i]);
        }
        replicate(temp_states[i], state);
        
        if(member(dict, state) != nullptr && cloned == false) {
            erase(dict, state);
        }
        delete state;
        state = nullptr;
        cloned = false;

        State* child = transition(temp_states[i], current_word[i]);
        if(child == nullptr) break;
        if(child->in_degree > 1) found_confluence = true;
        if(found_confluence) {
            // Confluence state and all the states after that is cloned.
            // Original ones are preserved in transducer.

            delete_transition(temp_states[i], current_word[i], child);
            set_transition(temp_states[i], current_word[i], copy_state(child));
            if(child->in_degree == 0) {
                dict.erase(*child);
                delete child;
            }
            cloned = true;
        }
        
        // Calculating common prefix and suffix.
        std::wstring common_prefix = longest_common_prefix(output(temp_states[i], current_word[i]), current_output);
        std::wstring word_suffix = remove_prefix(common_prefix, output(temp_states[i], current_word[i]));

        // Calculate residual to be pushed.
        current_output = remove_prefix(common_prefix, current_output);
        set_output(temp_states[i], current_word[i], common_prefix);

        state = transition(temp_states[i], current_word[i]);

        if(member(dict, state) != nullptr && cloned == false) {
            dict.erase(*state);
            
            // Make residual as a state output.
            if(final(state)) {
                set_state_output(state, word_suffix + state_output(state));
            }
            
            // Push residual.
            for(auto& iter : state->transition) {
                set_output(state, iter.first, word_suffix + output(state, iter.first));
            }

            insert(dict, state);
        }
        else {
            if(final(state)) {
                set_state_output(state, word_suffix + state_output(state));
            }
            
            for(auto& iter : state->transition) {
                set_output(state, iter.first, word_suffix + output(state, iter.first));
            }
        }
        
    }

    if(i == current_word.size()) {
        // current_word is a prefix of another word in transducer.

        if(i > 0) {
            set_transition(temp_states[i-1], current_word[i-1], temp_states[i]);
        }
        replicate(temp_states[i], state);
        if(member(dict, state) != nullptr && cloned == false) {
            erase(dict, state);
        }
        delete state;
        state = nullptr;
        cloned = false;

        set_final(temp_states[i], true);
        set_state_output(temp_states[i], current_output + state_output(temp_states[i]));
    }
    else {
        // Adding new suffix.

        for(int j = i + 1; j <= current_word.size(); j++) {
            set_transition(temp_states[j-1], current_word[j-1], temp_states[j]);
            set_output(temp_states[j-1], current_word[j-1], L"");
        }
        
        set_output(temp_states[i], current_word[i], current_output);
    
        set_final(temp_states[current_word.size()], true);
        set_state_output(temp_states[current_word.size()], L"");
    }

    // Lemma 1, Lemma 2, Proposition 1.
    for(int i = current_word.size(); i > 0; i--) {
        set_transition(temp_states[i-1], current_word[i-1],
                            find_minimized(dict, temp_states[i]));
        clear_state(temp_states[i]);
    }

    // Add initial state to the transducer.
    initial_state = find_minimized(dict, temp_states[0]);
    clear_state(temp_states[0]);
}

void tr_remove_word(transducer& dict, State** temp_states, State*& initial_state,
                 const std::wstring& current_word)
{
    // Make transducer minimal except for current_word
    State* state = initial_state;
    bool found_confluence = false;
    bool cloned = false;
    for(int i = 0; i < current_word.size(); i++) {
        if(i > 0) {
            set_transition(temp_states[i-1], current_word[i-1], temp_states[i]);
        }
        replicate(temp_states[i], state);
        
        if(member(dict, state) != nullptr && cloned == false) {
            erase(dict, state);
        }
        delete state;
        state = nullptr;
        cloned = false;

        State* child = transition(temp_states[i], current_word[i]);
        if(child->in_degree > 1) found_confluence = true;
        if(found_confluence) {
            // clone confluence state

            delete_transition(temp_states[i], current_word[i], child);
            set_transition(temp_states[i], current_word[i], copy_state(child));
            cloned = true;
        }

        state = transition(temp_states[i], current_word[i]);
    }
    set_transition(temp_states[current_word.size()-1], 
                   current_word[current_word.size()-1], 
                   temp_states[current_word.size()]);
    if(member(dict, state) != nullptr && cloned == false) {
        erase(dict, state);
    }
    replicate(temp_states[current_word.size()], state);
    delete state;
    state = nullptr;
    cloned = false;

    set_final(temp_states[current_word.size()], false);
    set_state_output(temp_states[current_word.size()], L"");
    
    int prefix = current_word.size();
    if(temp_states[current_word.size()]->transition.size() == 0) {
        // Remove needless states.
        while(prefix > 0) {
            if(final(temp_states[prefix-1]) || (temp_states[prefix-1]->transition.size() > 1)) {
                delete_transition(temp_states[prefix-1], current_word[prefix-1], temp_states[prefix]);
                delete_output(temp_states[prefix-1], current_word[prefix-1]);
                clear_state(temp_states[prefix]);
                prefix--;
                break;
            }

            delete_transition(temp_states[prefix-1], current_word[prefix-1], temp_states[prefix]);
            delete_output(temp_states[prefix-1], current_word[prefix-1]);
            clear_state(temp_states[prefix]);

            prefix--;
        }
    }

    // Pull the outputs right to the initial state.
    std::wstring common_prefix;
    for(int i = prefix; i > 0; i--) {
        common_prefix = pull_common_prefix(temp_states[i]);

        set_output(temp_states[i-1], current_word[i-1], 
                    output(temp_states[i-1], current_word[i-1]) + common_prefix);
    }

    // Make transducer minimal except for epsilon.
    for(int i = prefix; i > 0; i--) {
        set_transition(temp_states[i-1], current_word[i-1], 
                            find_minimized(dict, temp_states[i]));
        clear_state(temp_states[i]);
    }

    // Add initial state to the transducer.
    initial_state = find_minimized(dict, temp_states[0]);
    clear_state(temp_states[0]);
}