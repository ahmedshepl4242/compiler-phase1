#ifndef READ_INPUT_H
#define READ_INPUT_H

#include <string>
#include <set>
#include <map>
#include <stack>
#include <fstream>
#include <iostream>
#include <algorithm>
#include "NFA.h"
#include "utilities.h"

class ReadInput
{
public:
    // Containers to store parsed rules
    std::set<std::string> Keywords;
    std::set<std::string> Punctuations;
    std::map<std::string, NFA *> regular_definitions;
    std::map<std::string, NFA *> regular_expressions;
    NFA *routing_nfa;

    // Main method to read the rules from a file
    void read_lines(const std::string &rules_file_path);

private:
    // Helper methods for parsing different types of rules
    void get_keywords(std::string &line, int i);
    void get_punctuations(std::string &line, int i);
    void reset_word(std::string &word, std::stack<NFA *> &operands);
    static void remove_char_with_space(std::string &inputString, char c);
    void evaluate_expression(std::string &line, int start_index, std::string &name, bool type);
    static void do_one_operation(std::stack<NFA *> &operands, std::stack<char> &operators);
    void get_reg_def(std::string line, int index, std::string name);
    void finalize();
};

#endif // READ_INPUT_H
