#include "node.h"

// Initialize static member
int Node::counter = 0;

// Constructors
Node::Node(std::map<char, std::vector<Node *>> transitions)
{
    this->transitions = std::move(transitions);
    acceptance = false;
}

Node::Node(std::map<char, std::vector<Node *>> transitions, std::vector<Node *> epsilon_transitions, bool acceptance)
{
    this->id = std::to_string(counter++);
    this->acceptance = acceptance;
    this->transitions = std::move(transitions);
    this->epsilon_transitions = std::move(epsilon_transitions);
}

Node::Node(bool acceptance)
{
    id = std::to_string(counter++);
    this->acceptance = acceptance;
}

Node::Node(std::string &id)
{
    this->id = id;
    acceptance = false;
}

// Adding transitions
void Node::add_next_node(Node *new_node)
{
    epsilon_transitions.push_back(new_node);
}

void Node::add_next_node(char c, Node *new_node)
{
    transitions[c].push_back(new_node);
}

// Cloning
Node *Node::clone() const
{
    Node *newNode = new Node(this->acceptance);
    newNode->types = this->types;
    return newNode;
}

// Printing
void Node::printNode() const
{
    std::cout << "Node ID: " << id << ", Acceptance: " << acceptance << std::endl;

    // Print transitions
    std::cout << "Transitions:" << std::endl;
    for (const auto &entry : this->transitions)
    {
        char symbol = entry.first;
        const auto &next_nodes = entry.second;
        std::cout << "  " << symbol << " -> ";
        for (const auto &next_node : next_nodes)
        {
            std::cout << next_node->id << " ";
        }
        std::cout << std::endl;
    }

    // Print epsilon transitions
    std::cout << "Epsilon Transitions:" << std::endl;
    for (auto epsilon_node : epsilon_transitions)
    {
        std::cout << "  " << epsilon_node->id << std::endl;
    }
    std::cout << std::endl;
}
