#include <iostream>
#include <fstream>

#include <locale>

#include "tr.hpp"
#include "tr_utils.hpp"

int main(int argc, char** argv)
{
    std::locale::global(std::locale(""));

    transducer dict;
    State* temp_states[MAX_WORD_SIZE + 1];
    for(int i = 0; i < MAX_WORD_SIZE + 1; i++)
        temp_states[i] = new State;

    std::wifstream in(argv[1]);
    if(!in.is_open()) {
        std::wcout << L"File can't be open!" << std::endl;
        return 1;
    }

    build_transducer(dict, temp_states, in);
    State* initial_state = find_minimized(dict, temp_states[0]);

    for(int i = 0; i < MAX_WORD_SIZE + 1; i++)
        clear_state(temp_states[i]);

    std::wcout << "[INFO]: Calculating transducer's size." << std::endl;
    unsigned int states;
    unsigned int transitions;
    unsigned int finals;
    transducer_size(dict, states, transitions, finals);
    
    std::wcout << "======================================================================================" << std::endl;
    std::wcout << "Minimal acyclic subsequential transducer is built." << std::endl;
    std::wcout << "MSST has " << states << " states." << std::endl;
    std::wcout << "MSST has " << transitions << " transitions." << std::endl;
    std::wcout << "MSST has " << finals << " final states." << std::endl;
    std::wcout << "======================================================================================" << std::endl;
    

    std::wcout << std::endl;
    std::wcout << "Now you can perform some manipulations on the transducer representing given function." << std::endl;
    std::wcout << std::endl;
    std::wcout << "======================================================================================" << std::endl;
    std::wcout << "Available commands:" << std::endl;
    std::wcout << "1. output <input_word> - result of applying the function on <input_word>." << std::endl;
    std::wcout << "2. insert <input_word> <output_word> - adds given pair to the function." << std::endl;
    std::wcout << "3. insertfile <filename> - adds pairs from the given file to the function. " << std::endl;
    std::wcout << "4. remove <input_word> - removes the given word from the function." << std::endl;
    std::wcout << "5. removefile <filename> - removes pairs from the given file from the function." << std::endl;
    std::wcout << "6. dump <filename> - serializes the transducer to the file named filename." << std::endl;
    std::wcout << "7. trsize - prints transducer's size." << std::endl;
    std::wcout << "8. exit - terminates the program." << std::endl;
    std::wcout << "======================================================================================" << std::endl;


    std::wstring command;
    std::wstring input_word;
    std::wstring output_word;
    while(true) {
        std::wcout << L"> ";
        std::wcin >> command;

        if(command == L"output") {
            std::wcin >> input_word;
            std::wcout << L"[INFO]: Output: " << tr_output(dict, initial_state, input_word) << std::endl;
        }
        else if(command == L"insert") {
            std::wcin >> input_word >> output_word;
            tr_insert_word(dict, temp_states, initial_state, input_word, output_word);
            
            std::wcout << "[INFO]: Calculating transducer's size." << std::endl;
            transducer_size(dict, states, transitions, finals);            
            std::wcout << L"[UPDATE]: MSST has " << states << " states." << std::endl;
            std::wcout << L"[UPDATE]: MSST has " << transitions << " transitions." << std::endl;
            std::wcout << L"[UPDATE]: MSST has " << finals << " final states." << std::endl;
        }
        else if(command == L"insertfile") {
            std::wcin >> input_word;
            std::wifstream in(std::string(input_word.begin(), input_word.end()));
            if(in.is_open()) {
                while(in >> input_word >> output_word) {
                    tr_insert_word(dict, temp_states, initial_state, input_word, output_word);
                }
                
                std::wcout << "[INFO]: Calculating transducer's size." << std::endl;
                transducer_size(dict, states, transitions, finals);
                std::wcout << L"[UPDATE]: MSST has " << states << " states." << std::endl;
                std::wcout << L"[UPDATE]: MSST has " << transitions << " transitions." << std::endl;
                std::wcout << L"[UPDATE]: MSST has " << finals << " final states." << std::endl;
            }
            else {
                std::wcout << L"[ERROR]: There is no such a file." << std::endl;
            }
        }
        else if(command == L"remove") {
            std::wcin >> input_word;
            // if(tr_output(dict, initial_state, input_word) == L"there is no such a word")
            //     continue;
            tr_remove_word(dict, temp_states, initial_state, input_word);
            
            std::wcout << "[INFO]: Calculating transducer's size." << std::endl;
            transducer_size(dict, states, transitions, finals);
            std::wcout << L"[UPDATE]: MSST has " << states << " states." << std::endl;
            std::wcout << L"[UPDATE]: MSST has " << transitions << " transitions." << std::endl;
            std::wcout << L"[UPDATE]: MSST has " << finals << " final states." << std::endl;
        }
        else if(command == L"removefile") {
            std::wcin >> input_word;
            std::wifstream in(std::string(input_word.begin(), input_word.end()));
            if(in.is_open()) {
                while(in >> input_word >> output_word) {
                    // if(tr_output(dict, initial_state, input_word) == L"there is no such a word")
                    //     continue;

                    tr_remove_word(dict, temp_states, initial_state, input_word);
                }
                
                std::wcout << "[INFO]: Calculating transducer's size." << std::endl;
                transducer_size(dict, states, transitions, finals);
                std::wcout << L"[UPDATE]: MSST has " << states << " states." << std::endl;
                std::wcout << L"[UPDATE]: MSST has " << transitions << " transitions." << std::endl;
                std::wcout << L"[UPDATE]: MSST has " << finals << " final states." << std::endl;
            }
            else {
                std::wcout << L"[ERROR]: There is no such a file." << std::endl;
            }
        }
        else if(command == L"dump") {
            if(dict.size() > 15) {
                std::wcout << "[ERROR]: MSST is too big to be dumped." << std::endl;
                continue;
            }

            std::wcin >> input_word;
            std::wofstream out(std::string(input_word.begin(), input_word.end()));
            if(in.is_open()) {
                dump_transducer(dict, initial_state, out);

                std::wstring shell_command = L"dot -Tsvg ";
                shell_command += input_word + L" > tr_visualization.svg";
                system(std::string(shell_command.begin(), shell_command.end()).c_str());
                system("open tr_visualization.svg");
            }
            else {
                std::wcout << L"[ERROR]: There is no such a file." << std::endl;
            }
        }
        else if(command == L"trsize") {
            std::wcout << L"[INFO]: MSST size: " << dict.size() << std::endl;
        }
        else if(command == L"exit") {
            break;
        }
        else {
            std::wcout << L"[ERROR]: Wrong command. Try again." << std::endl;
        }
    }

    return 0;
}