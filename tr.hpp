#ifndef TR_HPP
#define TR_HPP

#include <map>
#include <unordered_map>
#include <string>

#define MAX_WORD_SIZE 1000

struct State {
     State()
        :is_final(false),
        in_degree(0),
        transition(),
        output(),
        state_output(L"")
    {}

    bool is_final = false;
    int in_degree = 0;
    std::map<wchar_t, State*> transition;
    std::map<wchar_t, std::wstring> output; 
    std::wstring state_output = L"";
};

std::size_t hash_value(const State& state);
struct StateHash {
    std::size_t operator()(const State& state) const {
        return hash_value(state);
    }
};

using transducer = std::unordered_map<State, State*, StateHash>;

bool final(State* state);
void set_final(State* state, bool final);

State* transition(State* state, wchar_t symbol);
void set_transition(State* from , wchar_t symbol, State* to);
void delete_transition(State* from, wchar_t symbol, State* to);

std::wstring state_output(State* state);
void set_state_output(State* state, std::wstring output);

std::wstring output(State* state, wchar_t symbol);
void set_output(State* state, wchar_t symbol, std::wstring output);
void delete_output(State* state, wchar_t symbol);

State* copy_state(State* state);
void clear_state(State* state);
void replicate(State* copy, State* state);

bool operator<(const State& s1, const State& s2);
bool operator==(const State& s1, const State& s2);

State* member(const transducer& dict, State* state);
void insert(transducer& dict, State* state);
void erase(transducer& dict, State* state);
State* find_minimized(transducer& dict, State* state);

void build_transducer(transducer& dict, State** temp_states, std::wistream& in);
void tr_insert_word(transducer& dict, State** temp_states, State*& initial_state,
                        std::wstring& current_word, std::wstring& current_output);
void tr_remove_word(transducer& dict, State** temp_states, State*& initial_state,
                        const std::wstring& current_word);

void dump_transducer(const transducer& dict, State* start, std::wostream& out);
std::wstring tr_output(const transducer& dict, State* initial_state, const std::wstring& input);

#endif /* TR_HPP */
