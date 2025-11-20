#ifndef NODE_H
#define NODE_H

#include <vector>
#include <map>
#include <iostream>
#include <set>
#include <string>

class Node
{
public:
    std::map<char, std::vector<Node *>> transitions; // input -> states
    std::vector<Node *> epsilon_transitions;
    std::string id;
    static int counter;
    bool acceptance;
    std::set<std::string> types;

    explicit Node(std::map<char, std::vector<Node *>> transitions);
    Node(std::map<char, std::vector<Node *>> transitions, std::vector<Node *> epsilon_transitions, bool acceptance);
    explicit Node(bool acceptance);
    explicit Node(std::string &id);
    Node() = default;

    void add_next_node(Node *new_node);
    void add_next_node(char c, Node *new_node);
    Node *clone() const;
    void printNode() const;
};

#endif // NODE_H
