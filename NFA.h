#ifndef NFA_H
#define NFA_H

#include <map>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include "node.h"

class NFA
{
public:
    Node *start_node;
    Node *end_node;
    std::map<std::string, Node *> node_map;
    std::string name;

    NFA(Node *start, Node *end);
    NFA();
    NFA(Node &start, Node &end);

    NFA *clone();
    void printNFA() const;
    void printTree(Node *current_node, int depth, std::unordered_set<Node *> &visited) const;
    void printTree() const;
};

#endif // NFA_H
