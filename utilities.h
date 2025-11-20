#ifndef UTILITIES_H
#define UTILITIES_H

#include <cassert>
#include <iostream>
#include <set>
#include <stack>
#include "NFA.h"
#include "node.h"

class utilities
{
public:
    static NFA *build_NFA(std::string &str);
    static NFA *build_empty_NFA();
    static NFA *concat_NFA(NFA *nfa11, NFA *nfa22);
    static NFA *star_NFA(NFA *nfa1);
    static NFA *plus_NFA(NFA *nfa1);
    static NFA *or_NFA(NFA *nfa11, NFA *nfa22);
    static NFA *or_all_NFAs(const std::vector<NFA *> &nfas);
    static void update_node_map(NFA *&nfa);
};

#endif
