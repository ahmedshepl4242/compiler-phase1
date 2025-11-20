#ifndef DFA_H
#define DFA_H

#include <map>
#include <set>
#include <queue>
#include <stack>
#include <vector>
#include <string>
#include "NFA.h"

class DFA
{
private:
    NFA *nfa;
    Node DFA_start_node;
    std::map<std::string, Node *> DFA_node_map;

    void is_accepted(Node *n) const;
    void handle_node_type(Node *n);
    static std::set<Node *> get_eq_epsilon_neighbors(Node *n);
    static std::string generate_node_id(const std::set<Node *> &nodes);
    std::set<Node *> handle_node_transactions(Node *n);

public:
    DFA(NFA *final_nfa);
    Node *convert_to_DFA();
    std::vector<Node *> minimize();
};

#endif
