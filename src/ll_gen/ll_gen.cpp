#include "ll_gen.hpp"

LLGenerator::LLGenerator(bool loud) {
    noisey = loud;
}        
LL1Table LLGenerator::generate(Grammar& G, string outname) {
    cout<<"[*] Generating Parser..."<<endl;
    auto table = makeTable(G);
    for (int i = 0; i < G.symMap.size(); i++) {
        cout<<i<<": "<<G.symMap.name(i)<<"\n";
    }
    cout<<"[*] Done."<<endl; 
    return table;
}


set<Symbol> LLGenerator::firstOfSequence(const vector<Symbol>& rhs, Grammar& G) {
    set<Symbol> result;
    if (rhs.empty()) {
        return {G.symMap.get("#")};
    }
    bool allNullable = true;
    for (auto X : rhs) {

        if (find(G.terminals.begin(), G.terminals.end(), X) != G.terminals.end()) {
            result.insert(X);
            allNullable = false;
            break;
        }

        for (auto t : G.firsts[X]) {
            if (t != G.symMap.get("#"))
                result.insert(t);
        }

        if (G.firsts[X].find(G.symMap.get("#")) == G.firsts[X].end()) {
            allNullable = false;
            break;
        }
    }

    if (allNullable)
        result.insert(G.symMap.get("#"));

    return result;
}

auto LLGenerator::makeTable(Grammar& G) -> map<Symbol,map<Symbol,Production>> {
    NullableCalculator nc;
    FirstSetCalculator firstcalc;
    FollowSetCalculator fscalc;
    nc.compute(G);
    firstcalc.compute(G);
    fscalc.compute(G, G.startSym);
    firstcalc.printFirsts(G);
    fscalc.printFollows(G);
    map<Symbol,map<Symbol,Production>> llone;
    for (auto A : G.nonterminals) {
        for (auto prod : G.productions[A]) {
            auto firstAlpha = firstOfSequence(prod.rhs, G);
            for (auto t : firstAlpha) {
                if (t != G.symMap.get("#")) {
                    llone[A][t] = prod;
                    cout<<"M["<<G.symMap.name(A)<<","<<G.symMap.name(t)<<"] = "<<prod.pid<<endl;
                }
            }
            if (firstAlpha.find(G.symMap.get("#")) != firstAlpha.end()) {
                for (auto b : G.follow[A]) {
                    llone[A][b] = prod;
                    cout<<"M["<<G.symMap.name(A)<<","<<G.symMap.name(b)<<"] = "<<prod.pid<<endl;
                }
            }
        }
    }
    return llone;
}