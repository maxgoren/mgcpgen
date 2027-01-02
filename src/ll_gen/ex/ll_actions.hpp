#ifndef ll_actions_hpp
#define ll_actions_hpp
#include "token.hpp"
#include <iostream>
#include <vector>
using namespace std;
struct astnode {
    Token token;
    astnode* left;
    astnode* right;
    astnode(Token t) : token(t), left(nullptr), right(nullptr) { }
};

void preorder(astnode* ast, int d) {
        if (ast != nullptr) {
            for (int i = 0; i < d; i++) cout<<" ";
            cout<<ast->token.getString()<<endl;
            preorder(ast->left, d + 1);
            preorder(ast->right, d + 1);
        }
}

// expr -> <op> expr
astnode* mkUnOp(vector<astnode*>& semStack) {
    astnode* c2 = semStack.back(); semStack.pop_back();
    astnode* op = semStack.back(); semStack.pop_back();
    op->left = c2;
    return op;
}

// expr -> expr <op> expr
astnode* mkBinOp(vector<astnode*>& semStack) {
    astnode* c2 = semStack.back(); semStack.pop_back();
    astnode* op = semStack.back(); semStack.pop_back();
    astnode* c1 = semStack.back(); semStack.pop_back();
    op->left = c1; op->right = c2;
    cout<<op->token.getString()<<": ";
    preorder(c1, 1);
    preorder(c2, 1);
    return op;
}

// val -> id | num
astnode* mkVal(vector<astnode*>& semStack) {
    astnode* t = semStack.back();
    semStack.pop_back();
    return t;
}

// val -> ( expr )
astnode* passThrough(vector<astnode*>& semStack) {
    semStack.pop_back();
    auto t = semStack.back();
    semStack.pop_back(); semStack.pop_back();
    return t;
}

#endif