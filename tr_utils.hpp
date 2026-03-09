#ifndef TR_UTILS_HPP
#define TR_UTILS_HPP

#include "tr.hpp"
#include <string>

std::wstring longest_common_prefix(const std::wstring& s1, const std::wstring& s2);
std::wstring remove_prefix(const std::wstring& s1, const std::wstring& s2);
std::wstring pull_common_prefix(State* state);

void transducer_size(const transducer& dict, unsigned int& states,
                                             unsigned int& transitions,
                                             unsigned int& final_states);

#endif /* TR_UTILS_HPP */