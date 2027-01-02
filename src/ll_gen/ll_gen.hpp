#ifndef ll_gen_hpp
#define ll_gen_hpp
#include <iostream>
#include <functional>
#include <set>
#include <map>
#include "../cfg/cfg.hpp"
#include "../cfg/calc_nullable.hpp"
#include "../cfg/calc_firsts.hpp"
#include "../cfg/calc_follows.hpp"
using namespace std;

using LL1Table = map<Symbol,map<Symbol,Production>>;


class LLGenerator {
    private:
        bool noisey;
        set<Symbol> firstOfSequence(const vector<Symbol>& rhs, Grammar& G);
        LL1Table makeTable(Grammar& G);
    public:
        LLGenerator(bool loud = false);        
        LL1Table generate(Grammar& G, string outname);
};


#endif