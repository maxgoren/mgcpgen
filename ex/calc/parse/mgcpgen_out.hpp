#include <vector>
#include <map>
#include <set>
#include <functional>
#include "semanticrecord.hpp"
using namespace std; 
enum NTSYMBOL {
	 DOLLARACCEPT = 44,
sp, STMT, EXP, AEXP, ADDOP, TERM, 
MULOP, FACT, PRI
};
const static char* nonTermAsStr[] = {
	 "$$", "sp", "STMT", "EXP", "AEXP", "ADDOP", "TERM", 
	 "MULOP", "FACT", "PRI"
};
struct Production {
	 int id;
	 int lhs;
	 vector<int> rhs;
	 string actsym;
 }; 

static const int mgc_pgen_num_prod = 18;

static const Production prod[] = {
 	 {0, 0, {}, ""},

	 {1,sp, {STMT},""}, 
	 {2,STMT, {TK_PRINT, EXP},"@mkPrint"}, 
	 {3,STMT, {AEXP},""}, 
	 {4,AEXP, {AEXP, TK_ASSIGN, EXP},"@binop"}, 
	 {5,AEXP, {EXP},""}, 
	 {6,EXP, {EXP, ADDOP, TERM},"@binop"}, 
	 {7,EXP, {TERM},""}, 
	 {8,TERM, {TERM, MULOP, FACT},"@binop"}, 
	 {9,TERM, {FACT},""}, 
	 {10,FACT, {TK_MINUS, PRI},"@unary"}, 
	 {11,FACT, {PRI},""}, 
	 {12,PRI, {TK_LPAREN, EXP, TK_RPAREN},"@pass"}, 
	 {13,PRI, {TK_NUM},"@mkNum"}, 
	 {14,PRI, {TK_ID},"@mkId"}, 
	 {15,ADDOP, {TK_PLUS},""}, 
	 {16,ADDOP, {TK_MINUS},""}, 
	 {17,MULOP, {TK_MUL},""}, 
	 {18,MULOP, {TK_DIV},""}
};
static const int goTab_row_0[] = {6,STMT, 11, EXP, 8, AEXP, 9, TERM, 7, FACT, 6, PRI, 1};
static const int goTab_row_2[] = {1,PRI, 12};
static const int goTab_row_5[] = {4,EXP, 13, TERM, 7, FACT, 6, PRI, 1};
static const int goTab_row_7[] = {1,MULOP, 16};
static const int goTab_row_8[] = {1,ADDOP, 19};
static const int goTab_row_10[] = {4,EXP, 21, TERM, 7, FACT, 6, PRI, 1};
static const int goTab_row_16[] = {2,FACT, 23, PRI, 1};
static const int goTab_row_19[] = {3,TERM, 24, FACT, 6, PRI, 1};
static const int goTab_row_20[] = {4,EXP, 25, TERM, 7, FACT, 6, PRI, 1};

static const int mgc_pgen_num_goTab_rows = 26;

static const int *goTab[] = {
	 goTab_row_0, 	 NULL, 	 goTab_row_2, 	 NULL, 	 NULL, 
	 goTab_row_5, 	 NULL, 	 goTab_row_7, 	 goTab_row_8, 	 NULL, 
	 goTab_row_10, 	 NULL, 	 NULL, 	 goTab_row_8, 	 NULL, 
	 NULL, 	 goTab_row_16, 	 NULL, 	 NULL, 	 goTab_row_19, 
	 goTab_row_20, 	 goTab_row_8, 	 NULL, 	 NULL, 	 goTab_row_7, 
	 goTab_row_8
};

static const int actTab_row_0[] = {5,TK_NUM, 4, TK_PRINT, 10, TK_MINUS, 2, TK_LPAREN, 5, TK_ID, 3};
static const int actTab_row_1[] = {7,TK_PLUS, -11, TK_MINUS, -11, TK_MUL, -11, TK_DIV, -11, TK_ASSIGN, -11, TK_RPAREN, -11, TK_EOI, -11};
static const int actTab_row_2[] = {3,TK_NUM, 4, TK_LPAREN, 5, TK_ID, 3};
static const int actTab_row_3[] = {7,TK_PLUS, -14, TK_MINUS, -14, TK_MUL, -14, TK_DIV, -14, TK_ASSIGN, -14, TK_RPAREN, -14, TK_EOI, -14};
static const int actTab_row_4[] = {7,TK_PLUS, -13, TK_MINUS, -13, TK_MUL, -13, TK_DIV, -13, TK_ASSIGN, -13, TK_RPAREN, -13, TK_EOI, -13};
static const int actTab_row_5[] = {4,TK_NUM, 4, TK_MINUS, 2, TK_LPAREN, 5, TK_ID, 3};
static const int actTab_row_6[] = {7,TK_PLUS, -9, TK_MINUS, -9, TK_MUL, -9, TK_DIV, -9, TK_ASSIGN, -9, TK_RPAREN, -9, TK_EOI, -9};
static const int actTab_row_7[] = {7,TK_PLUS, -7, TK_MINUS, -7, TK_MUL, 15, TK_DIV, 14, TK_ASSIGN, -7, TK_RPAREN, -7, TK_EOI, -7};
static const int actTab_row_8[] = {4,TK_PLUS, 18, TK_MINUS, 17, TK_ASSIGN, -5, TK_EOI, -5};
static const int actTab_row_9[] = {2,TK_ASSIGN, 20, TK_EOI, -3};
static const int actTab_row_11[] = {1,DOLLARACCEPT, 0};
static const int actTab_row_12[] = {7,TK_PLUS, -10, TK_MINUS, -10, TK_MUL, -10, TK_DIV, -10, TK_ASSIGN, -10, TK_RPAREN, -10, TK_EOI, -10};
static const int actTab_row_13[] = {3,TK_PLUS, 18, TK_MINUS, 17, TK_RPAREN, 22};
static const int actTab_row_14[] = {4,TK_NUM, -18, TK_MINUS, -18, TK_LPAREN, -18, TK_ID, -18};
static const int actTab_row_15[] = {4,TK_NUM, -17, TK_MINUS, -17, TK_LPAREN, -17, TK_ID, -17};
static const int actTab_row_17[] = {4,TK_NUM, -16, TK_MINUS, -16, TK_LPAREN, -16, TK_ID, -16};
static const int actTab_row_18[] = {4,TK_NUM, -15, TK_MINUS, -15, TK_LPAREN, -15, TK_ID, -15};
static const int actTab_row_21[] = {3,TK_PLUS, 18, TK_MINUS, 17, TK_EOI, -2};
static const int actTab_row_22[] = {7,TK_PLUS, -12, TK_MINUS, -12, TK_MUL, -12, TK_DIV, -12, TK_ASSIGN, -12, TK_RPAREN, -12, TK_EOI, -12};
static const int actTab_row_23[] = {7,TK_PLUS, -8, TK_MINUS, -8, TK_MUL, -8, TK_DIV, -8, TK_ASSIGN, -8, TK_RPAREN, -8, TK_EOI, -8};
static const int actTab_row_24[] = {7,TK_PLUS, -6, TK_MINUS, -6, TK_MUL, 15, TK_DIV, 14, TK_ASSIGN, -6, TK_RPAREN, -6, TK_EOI, -6};
static const int actTab_row_25[] = {4,TK_PLUS, 18, TK_MINUS, 17, TK_ASSIGN, -4, TK_EOI, -4};

static const int mgc_pgen_num_actTab_rows = 26;

static const int *actTab[] = {
	 actTab_row_0, 	 actTab_row_1, 	 actTab_row_2, 	 actTab_row_3, 	 actTab_row_4, 
	 actTab_row_5, 	 actTab_row_6, 	 actTab_row_7, 	 actTab_row_8, 	 actTab_row_9, 
	 actTab_row_5, 	 actTab_row_11, 	 actTab_row_12, 	 actTab_row_13, 	 actTab_row_14, 
	 actTab_row_15, 	 actTab_row_5, 	 actTab_row_17, 	 actTab_row_18, 	 actTab_row_5, 
	 actTab_row_5, 	 actTab_row_21, 	 actTab_row_22, 	 actTab_row_23, 	 actTab_row_24, 
	 actTab_row_25
};


static const map<string, function<AST*(vector<SemanticRecord<AST>>&)>> actions = {
	 {"binop",binop}, 
	 {"mkId",mkId}, 
	 {"mkNum",mkNum}, 
	 {"mkPrint",mkPrint}, 
	 {"pass",pass}, 
	 {"unary",unary}

};
