#include "NFA.h"
#include <iostream>

// Constructors
NFA::NFA(Node *start, Node *end) : start_node(start), end_node(end) {}
NFA::NFA() : start_node(nullptr), end_node(nullptr) {}
NFA::NFA(Node &start, Node &end)
{
    start_node = &start;
    end_node = &end;
}

// Clone Method
NFA *NFA::clone()
{
    NFA *nfa = new NFA();
    std::unordered_map<Node *, Node *> mapping;
    for (const auto &it : this->node_map)
    {
        mapping[it.second] = it.second->clone();
    }
    for (const auto &it : this->node_map)
    {
        for (const auto &it2 : it.second->transitions)
        {
            for (Node *n : it2.second)
            {
                mapping[it.second]->add_next_node(it2.first, mapping[n]);
            }
        }
        for (Node *epsilon_node : it.second->epsilon_transitions)
        {
            mapping[it.second]->add_next_node(mapping[epsilon_node]);
        }
    }
    nfa->name = this->name;
    nfa->start_node = mapping[this->start_node];
    nfa->end_node = mapping[this->end_node];
    return nfa;
}

// Print Methods
void NFA::printNFA() const
{
    std::cout << "NFA Name: " << name << std::endl;
    if (start_node != nullptr)
    {
        std::cout << "Start Node: " << start_node->id << std::endl;
    }
    else
    {
        std::cout << "Start Node: nullptr" << std::endl;
    }
    if (end_node != nullptr)
    {
        std::cout << "End Node: " << end_node->id << std::endl;
    }
    else
    {
        std::cout << "End Node: nullptr" << std::endl;
    }
    std::cout << "Nodes in the NFA:" << std::endl;
    for (const auto &entry : node_map)
    {
        std::cout << "Node ID: " << entry.first << std::endl;
        entry.second->printNode();
    }
}

void NFA::printTree(Node *current_node, int depth, std::unordered_set<Node *> &visited) const
{
    if (current_node == nullptr || visited.count(current_node) > 0)
    {
        return;
    }
    visited.insert(current_node);
    for (int i = 0; i < depth; ++i)
    {
        std::cout << "  ";
    }
    std::cout << "|-- Node ID: " << current_node->id << ", Acceptance: " << current_node->acceptance << std::endl;

    for (const auto &entry : current_node->transitions)
    {
        for (Node *next_node : entry.second)
        {
            printTree(next_node, depth + 1, visited);
        }
    }
    for (Node *epsilon_node : current_node->epsilon_transitions)
    {
        printTree(epsilon_node, depth + 1, visited);
    }
}

void NFA::printTree() const
{
    std::cout << "NFA Name: " << name << std::endl;
    std::cout << "Start Node: " << (start_node ? start_node->id : "nullptr") << std::endl;
    std::cout << "End Node: " << (end_node ? end_node->id : "nullptr") << std::endl;

    std::unordered_set<Node *> visited;
    std::cout << "Nodes in the NFA:" << std::endl;
    printTree(start_node, 0, visited);
}
