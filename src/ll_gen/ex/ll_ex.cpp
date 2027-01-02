#include "ll_parse.hpp"

int main() {
    Grammar G;
    G.readGrammarFile("llone.mgrm", true, true);
    LLGenerator llgen;
    auto t = llgen.generate(G, "ok");
    auto ast = parse(G, t, "2+3*4");
    preorder(ast, 1);
    return 0;
}