#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include "Node.h"

// Function to load DFA transition table
std::map<std::string, std::map<char, std::string>> load_transition_table(const std::string &file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
    {
        throw std::runtime_error("Unable to open transition table file.");
    }

    std::map<std::string, std::map<char, std::string>> transition_table;
    std::string line, current_state;

    while (std::getline(file, line))
    {
        if (line.find("State: ") == 0)
        {
            current_state = line.substr(7);
            transition_table[current_state] = {};
        }
        else if (!line.empty() && current_state.size() > 0)
        {
            char input = line[2];
            std::string next_state = line.substr(6);
            transition_table[current_state][input] = next_state;
        }
    }

    file.close();
    return transition_table;
}

// Tokenize input using DFA
void tokenize(const std::string &input, const std::map<std::string, std::map<char, std::string>> &transition_table, const std::string &start_state)
{
    std::string current_state = start_state;
    std::string token;
    for (char c : input)
    {
        if (transition_table.at(current_state).count(c))
        {
            current_state = transition_table.at(current_state).at(c);
            token += c;
        }
        else
        {
            if (!token.empty())
            {
                std::cout << "Token: " << token << ", State: " << current_state << std::endl;
                token.clear();
                current_state = start_state;
            }
            else
            {
                std::cerr << "Unrecognized character: " << c << std::endl;
            }
        }
    }

    if (!token.empty())
    {
        std::cout << "Token: " << token << ", State: " << current_state << std::endl;
    }
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        std::cerr << "Usage: " << argv[0] << " <dfa_transition_table> <source_code>" << std::endl;
        return 1;
    }

    std::string transition_table_path = argv[1];
    std::string source_code_path = argv[2];

    try
    {
        // Load DFA transition table
        auto transition_table = load_transition_table(transition_table_path);

        // Read source code
        std::ifstream source_code(source_code_path);
        if (!source_code.is_open())
        {
            throw std::runtime_error("Unable to open source code file.");
        }

        std::string input((std::istreambuf_iterator<char>(source_code)), std::istreambuf_iterator<char>());
        source_code.close();

        // Tokenize input
        tokenize(input, transition_table, "0"); // Assuming state "0" is the start state
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
