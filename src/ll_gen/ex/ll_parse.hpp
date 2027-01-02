#ifndef ll_parse_hpp
#define ll_parse_hpp
#include "ll_actions.hpp"
#include "lexer_matrix.h"
#include "lexer.hpp"
#include "buffer.hpp"
#include <iostream>
#include <map>
#include <vector>
#include "../ll_gen.hpp"
#include "../../cfg/cfg.hpp"
using namespace std;


typedef astnode* (*actFunc)(vector<astnode*>& semStack);

map<string,actFunc> actions = { {"@mkBinOp", &mkBinOp}, {"@mkVal", &mkVal}, { "@pass", &passThrough} };

using LL1Table = map<Symbol,map<Symbol,Production>>;

astnode* parse(Grammar& G, LL1Table& table, string expr) {
    Lexer lexer;
    StringBuffer sb;
    sb.init(expr);
    auto t = lexer.lex(&sb);
    int state = G.startSym;
    int i = 0;
    vector<int> ps = {TK_EOI, G.symMap.get("sp")};
    vector<astnode*> semStack;
    for (;!ps.empty() && i < t.size();) {
        Token current = t[i];
        state = ps.back();
        cout<<"[ "<<G.symMap.name(state)<<"("<<state<<"), "<<current.getString()<<"("<<current.getSymbol()<<") ] - ";
        if (G.symMap.name(state).at(0) == '@') {
            cout<<"Action time: "<<G.symMap.name(state)<<endl;
            ps.pop_back();
            if (actions.find(G.symMap.name(state)) != actions.end()) {
                cout<<"Boom shakalah!"<<endl;
                semStack.push_back(actions[G.symMap.name(state)](semStack));
            }
            continue;
        }
        if (state == TK_EOI && current.getSymbol() == TK_EOI) {
            cout<<"Accepted!"<<endl;
            break;
        } else if (G.isTerminal(state)) {
            if (state == current.getSymbol()) {
                cout<<"Match."<<endl;
                semStack.push_back(new astnode(current));
                ps.pop_back();
                i++;
            } else {
                cout<<"Unexpected token: "<<current.getString()<<endl;
                return nullptr;
            }
        }else {
            if (table[state].count(current.getSymbol())) {
                cout<<"Predict."<<endl;
                vector<Symbol> tmpst;
                cout<<"Expanding "<<G.symMap.name(table[state][current.getSymbol()].lhs)<<endl;
                for(Symbol s : table[state][current.getSymbol()].rhs) {
                    cout<<"\t Push: "<<G.symMap.name(s)<<endl;
                    tmpst.push_back(s);
                }
                ps.pop_back();
                while (!tmpst.empty()) {
                    ps.push_back(tmpst.back());
                    tmpst.pop_back();
                }
            } else{
                ps.pop_back();
            }
        }
    }
    auto ast = semStack.back();
    preorder(ast, 1);
    return ast;
}

#endif