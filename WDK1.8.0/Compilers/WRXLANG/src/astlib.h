#ifndef _ASTLIB_H_
#define _ASTLIB_H_

#include <stdarg.h>
#ifndef _INC_STDIO
#include <stdio.h>
#endif
#ifndef _INC_STDLIB
#include <stdlib.h>
#endif
#ifndef _STDBOOL_H
#include <stdbool.h>
#endif
#ifndef _INC_CTYPE
#include <ctype.h>
#endif
#ifndef _MATH_H_
#include <math.h>
#endif
#ifndef _INC_STRING
#include <string.h>
#endif

#include "assembler.h"

#define MAX_TOKENS 	8192
#define LOW_PART	0
#define HIGH_PART	8

#define NODE_COMP		NODE_EQUAL
#define FALSE_INDEX		0
#define TRUE_INDEX		1 


int label_count = 0;
int tok_count = 0;
int tok_pos = 0;
int stack_i = 0;
int declcount = 0;

int loop_begin_label = -1;
int loop_end_label = -1;

int error_code = 0;
int error_line = 0;
const char *error_msgs[];

char *code_buf = NULL;
size_t code_len = 0;

char *data_buf = NULL;
size_t data_len = 0;

char *func_buf = NULL;
size_t func_len = 0;

bool func_decl = false;
bool has_ssp = false;
bool div_word_used = false;

char* final_buf = NULL;
char* function = NULL;

bool word_decl = false;
bool word_attr = false;
bool is_param = false;

int pointer_read_width = 1;
bool force_byte_index = false;

typedef enum {
    WIDTH_BYTE = 1,
    WIDTH_WORD = 2
} ExprWidth;

ExprWidth expression_width = WIDTH_BYTE;

int left_var = -1;

typedef enum {
	PARSER,
	GENERATOR
} StepType;

typedef enum {
    // especiais
    TOK_EOF,
    TOK_NUM,
    TOK_IDENT,

    // aritméticos
    TOK_PLUS, TOK_MINUS,
    TOK_MUL, TOK_DIV, TOK_MOD,
    TOK_EXP,              // **

    // shifts
    TOK_SHL, TOK_SHR,     // << >>

    // bitwise
    TOK_AND_BIT,          // &
    TOK_OR_BIT,           // |
    TOK_XOR_BIT,          // ^
    TOK_NOT_BIT,          // ~

    // lógicos
    TOK_NOT,              // !
    TOK_AND,              // &&
    TOK_OR,               // ||

    // relacionais
    TOK_EQUAL_EQUAL,      // ==
    TOK_NOT_EQUAL,        // !=
    TOK_LESS, TOK_GREATER,
    TOK_LESS_EQ, TOK_GREATER_EQ,

    // atribuição
    TOK_ASSIGN,           // =

    // pontuação
    TOK_LPAREN, TOK_RPAREN,	// ( )
    TOK_LBRACE,	TOK_RBRACE,	// { }
    TOK_LBRACKET, TOK_RBRACKET, // [ ]

    TOK_SEMI,				// ;
    TOK_COMMA,				// ,

    // keywords
    TOK_IF,
    TOK_ELSE,
    TOK_WHILE,
    TOK_BREAK,
	TOK_CONTINUE,
	TOK_BYTE,
	TOK_WORD,
	TOK_QUOTE,
	TOK_STRING,
	TOK_RETURN,
	TOK_ASM,
	TOK_INC,
	TOK_DEC,
	TOK_GLOBAL,
	TOK_LOCAL,
	TOK_AUTO
} TokenType;


typedef struct {
    TokenType type;
    int value;
    char text[64];
    int line;
} Token;

Token* peek();
Token tokens[MAX_TOKENS];

typedef enum {
	R0, R1, R2, R3, R4, R5, R6, R7,
	LITERAL,
	REGISTER
} OperandType;

typedef enum {
	NODE_ADD,
    NODE_SUB,
    NODE_MUL,
    NODE_DIV,
    NODE_AND_BIT,
    NODE_OR_BIT,
    NODE_XOR_BIT,
    NODE_NOT_BIT,
    NODE_SHT_LEFT,
    NODE_SHT_RIGHT,
    NODE_EQUAL,
    NODE_DIFF,
    NODE_LESS,
    NODE_GREAT,
    NODE_LESS_EQ,
    NODE_GREAT_EQ,
    NODE_MOD,
    NODE_NOT,
    NODE_EXP,
    NODE_NUM,
    NODE_IDENT,
    NODE_OR,
    NODE_AND,
    NODE_ASSIGN,
    NODE_POINTER,
    NODE_CALL,
    NODE_STRING,
    NODE_ADDRESS,
    NODE_NEG,
    NODE_INC,
    NODE_DEC
} NodeType;

typedef struct CTX {
	int RX;
	int PX;
} CTX;

typedef enum {
    TYPE_BYTE = 1,
    TYPE_WORD = 2
} VarType;

typedef enum {
    PARAM_SCOPE_AUTO,
    PARAM_SCOPE_GLOBAL,
    PARAM_SCOPE_LOCAL
} ParamScopeMode;

typedef enum {
    GLOBAL,
    LOCAL,
    PARAM
} ScopeType;

typedef struct {
    int global_label;
    int end_label;
} AutoDispatchLabels;

typedef struct AST {
    NodeType type;
    int value;          // usado se NODE_NUM
    char *ident;        // usado se NODE_IDENT
    struct AST *left;
    struct AST *right;
    
    // novo
    struct AST **args;
    int arg_count;
    int arg_bytes;
    VarType *arg_types; // NOVO
} AST;

static AST *write_address_context = NULL;

typedef struct {
    char *name;
    int addr;
    VarType type;
    ScopeType scope;
    ScopeType scopeval;
    ParamScopeMode param_mode;
    
    // Vetores
    int array_size;
    bool is_array;
    bool is_string;
} Symbol;



typedef enum {
    STMT_EXPR,
    STMT_IF,
    STMT_WHILE,
    STMT_BREAK,
	STMT_CONTINUE,
	STMT_DECL,
	STMT_FUNCTION,
	STMT_RETURN,
	STMT_ASM
} StmtType;

typedef struct Stmt {
    StmtType type;
    AST *expr;
    struct Stmt *then_branch;
    struct Stmt *else_branch;
    struct Stmt *body;
    struct Stmt *next;
    
	char *func_name;
    struct Stmt *func_body;
    
    // --- NOVO ---
    char *ident;
    VarType vtype;
    
    //Vetores
    int array_size;
    bool is_array;
    
    // Inicialização de vetores
    AST **array_values;
    int array_count;
} Stmt;

typedef struct Scope {
	Symbol *var;
	int vars;
	int childs;
	int type;
	int allocs;
	struct Scope **child;
	struct Scope *parent;
} Scope;

Scope *global_scope = NULL;
Scope *current_scope = NULL;
Scope *scope_var = NULL;
CTX ctx;
ParamScopeMode current_param_mode = PARAM_SCOPE_GLOBAL;

typedef struct {
    bool word_decl;
    bool word_attr;
    bool is_param;

    int pointer_read_width;
    ExprWidth expression_width;

    int rx;
} GenContext;

GenContext save_gen_context(void){
    GenContext state;

    state.word_decl = word_decl;
    state.word_attr = word_attr;
    state.is_param = is_param;

    state.pointer_read_width = pointer_read_width;
    state.expression_width = expression_width;

    state.rx = ctx.RX;

    return state;
}

void restore_gen_context(GenContext state){
    word_decl = state.word_decl;
    word_attr = state.word_attr;
    is_param = state.is_param;

    pointer_read_width = state.pointer_read_width;
    expression_width = state.expression_width;

    ctx.RX = state.rx;
}

AST *parse_expression();
AST *parse_assign();
AST *parse_logical_or();
AST *parse_logical_and();
AST *parse_relational();
AST *parse_add();
AST *parse_mul();
AST *parse_unary();
AST *parse_primary();
AST *parse_postfix();

Stmt* parse_statement();
int eval(AST*, bool*);
int gen(AST*, bool, int);
int gen_stmt(Stmt*);
int gen_incdec_ident(AST*, bool, int);
int gen_incdec_pointer(AST*, bool, int);
int get_param_pointee_type(const char*);

// Protótipos
ExprWidth infer_node_width(AST *node);
ExprWidth infer_eval_width(AST *node);
void infer_pointer_reads(AST *node, ExprWidth expected);
void gen_zero_extend_word(int rx);

const char* math_operation[] = {
	"ADD",
	"SUB",
	"MUL",
	"DIV",
	"AND",
	"OR",
	"XOR",
	"NOT",
	"SHL",
	"SHR",
	"BT"
};
	
const char* cond_state[] = {
	"CDR",
	"STD 1"
};

typedef enum {
    ERR_NONE = 0,
    ERR_LEX_INVALID_CHAR,

    ERR_EXPECT_SEMI,
    ERR_EXPECT_RPAREN,
    ERR_EXPECT_LPAREN,
    ERR_EXPECT_LBRACE,
    ERR_EXPECT_RBRACE,
    ERR_EXPECT_EXPR,
    ERR_UNDECLARED_VARIABLE,
    ERR_EXPECT_STMT,
    ERR_UNEXPECTED_TOKEN,
    ERR_IMCOMPATIBLE_TYPE,
    ERR_INVALID_SHIFT_COUNT
} ErrorCode;

const char *error_msgs[] = {
    "No error",
    "Invalid character",
    "Expected ';'",
    "Expected ')'",
    "Expected '('",
    "Expected '{",
    "Expected '}'",
    "Expected expression",
    "Undeclared variable",
    "Expected statement",
    "Unexpected token",
    "Imcompatible Type",
    "Invalid Shift Count"
};

// Criação de funções
// -----------------------------------------------------------------------

#define MAX_PARAMS 32
typedef struct {
    char name[32];
    VarType ret_type;
    int param_count;
    VarType param_types[MAX_PARAMS]; // CHANGE
    VarType pointee_types[MAX_PARAMS];
    ParamScopeMode param_modes[MAX_PARAMS];
    bool explicit_globals[MAX_PARAMS];
} Function;

#define MAX_FUNCTIONS 64
Function functab[MAX_FUNCTIONS];
int funccount = 0;

int find_function(const char *name) {
    for (int i = 0; i < funccount; i++)
        if (strcmp(functab[i].name, name) == 0)
            return i;
    return -1;
}

#include <stdio.h>
#include <string.h>

void replace_buffer(char *buffer, const char *old_str, const char *new_str) {
    char *pos;
    size_t old_len = strlen(old_str);
    size_t new_len = strlen(new_str);

    if (old_len == 0)
        return;

    while ((pos = strstr(buffer, old_str)) != NULL) {
        size_t remaining = strlen(pos + old_len);

        if (new_len != old_len) {
            memmove(
                pos + new_len,
                pos + old_len,
                remaining + 1
            );
        }

        memcpy(pos, new_str, new_len);
    }
}

/*
bool add_function(const char *name, VarType type, int param_count) {
    if (find_function(name) != -1) {
        printf("[error] function '%s' already exists\n", name);
        return false;
    }

    strcpy(functab[funccount].name, name);
    functab[funccount].ret_type = type;
    functab[funccount].param_count = param_count;
    funccount++;
    return true;
}
*/

// CHANGE

bool add_function(const char *name, VarType type, int param_count, const VarType *param_types, const ParamScopeMode *param_modes, const bool *explicit_globals) {
    if (find_function(name) != -1) {
        printf("[error] function '%s' already exists\n", name);
        return false;
    }

    if (funccount >= MAX_FUNCTIONS ||
        param_count > MAX_PARAMS) {
        printf("[error] function table limit exceeded\n");
        return false;
    }

    Function *func = &functab[funccount];

    strcpy(func->name, name);
    func->ret_type = type;
    func->param_count = param_count;

    for (int i = 0; i < param_count; i++){
	    func->param_types[i] = param_types[i];
	    func->param_modes[i] = param_modes[i];
	    func->explicit_globals[i] = explicit_globals[i];
	    func->pointee_types[i] = 0;
	}

    funccount++;
    return true;
}

// -----------------------------------------------------------------------

Scope *create_scope(){
	Scope *scope = calloc(1, sizeof(Scope));
	/*
	scope->var = NULL;
	scope->parent = NULL;
	scope->child = NULL;
	scope->childs = 0;
	scope->type = GLOBAL;
	scope->allocs = 0;
	scope->vars = 0;
	*/
	return scope;
}

void enter_scope(StepType type, StmtType stype){
	Scope *parent = current_scope;
	int i = parent->childs;
	if(type == PARSER){
		parent->child = realloc(parent->child, (i + 1) * sizeof(Scope*));
		parent->child[i] = calloc(1, sizeof(Scope));
		parent->child[i]->parent = parent;
	}
	parent->childs++;
	current_scope = parent->child[i];
	current_scope->type = stype;
	current_scope->allocs = 0;
}

void leave_scope(){
	current_scope->childs = 0;
	current_scope = current_scope->parent;
}

int find_local_var(const char *name) {
    for (int i = 0; i < current_scope->vars; i++) {
        if (strcmp(current_scope->var[i].name, name) == 0)
            return i;
    }
    return -1;
}

int find_vars(const char *name){
	scope_var = current_scope;
	while(scope_var){
		for (int i = 0; i < scope_var->vars; i++) {
	        if (strcmp(scope_var->var[i].name, name) == 0)
	            return i;
    	}
    	scope_var = scope_var->parent;
	}
    return -1;
}

bool add_var(char *name, VarType type, ScopeType scope, int addr) {
	int var_i = find_local_var(name);
    if (var_i != -1) {
    	if(error_code == ERR_NONE){
    		error_code = ERR_UNEXPECTED_TOKEN;
    		error_line = peek()->line;
		}
    	printf("[error] the variable '%s' already exists!\r\n", name);
        return false;
    }
	
	int i = current_scope->vars;
	current_scope->var = realloc(current_scope->var, (i + 1) * sizeof(Symbol));
	
	current_scope->var[i].name = name;
    current_scope->var[i].type = type;
    current_scope->var[i].scope = scope;
    current_scope->var[i].scopeval = scope;
    current_scope->var[i].addr = addr;
    current_scope->var[i].array_size = 1;
    current_scope->var[i].is_array = false;
    current_scope->var[i].is_string = false;
    current_scope->var[i].param_mode = PARAM_SCOPE_GLOBAL;
    current_scope->vars++;
    
    return true;
}

bool get_error(){
	if (error_code != ERR_NONE) {
		--tok_pos;
	    printf("[Error] %s at line %d after '%s' token\r\n", error_msgs[error_code], error_line, peek()->text);
	    return true;
	}
	return false;
}

#define EMIT_FUNC(...) emit(&func_buf, &func_len, __VA_ARGS__)
#define EMIT_CODE(...) (!func_decl) ? emit(&code_buf, &code_len, __VA_ARGS__) : EMIT_FUNC(__VA_ARGS__)
#define EMIT_DATA(...) emit(&data_buf, &data_len, __VA_ARGS__)


void emit(char **buf, size_t *len, const char *fmt, ...)
{
    va_list args;
    va_start(args, fmt);

    // 1) Descobrir tamanho necessário
    va_list args_copy;
    va_copy(args_copy, args);
    int needed = vsnprintf(NULL, 0, fmt, args_copy);
    va_end(args_copy);

    if (needed <= 0) {
        va_end(args);
        return;
    }

    // 2) Realocar buffer
    char *new_buf = realloc(*buf, *len + needed + 1);
    if (!new_buf) {
        va_end(args);
        return; // ou tratar erro
    }

    *buf = new_buf;

    // 3) Escrever no final
    vsnprintf(*buf + *len, needed + 1, fmt, args);

    *len += needed;

    va_end(args);
}

void skip_spaces(char **p, int *line) {
    while (**p) {
        // espaços
        if (isspace(**p)) {
        	if(**p == '\n') (*line)++;
			(*p)++;
			continue; 
		}

        // comentário de linha
        if ((*p)[0]=='/' && (*p)[1]=='/') {
            (*p)+=2;
            while(**p && **p!='\n') (*p)++;
            continue;
        }

        // comentário em blocos
        if ((*p)[0]=='/' && (*p)[1]=='*') {
            (*p)+=2;
            while(**p && !((*p)[0]=='*' && (*p)[1]=='/')) (*p)++;
            if (**p) (*p)+=2;
            continue;
        }

        break;
    }
}

int is_alpha(char c) {
    return (c >= 'A' && c <= 'Z') ||
           (c >= 'a' && c <= 'z') ||
            c == '_' || c == '.';
}

int is_alnum(char c) {
    return is_alpha(c) || (c >= '0' && c <= '9');
}

int is_hexa(const char* c){
	return ((c[0] == 'H' || c[0] == 'h') && c[1] == '\'') || c[0] == '$' || (c[0] == '0' && c[1] == 'x');
}

Token* peek() { return &tokens[tok_pos]; }
Token* next() { return &tokens[tok_pos++]; }

bool match(TokenType t) {
    if (peek()->type == t) {
        tok_pos++;
        return true;
    }
    
    return false;
}

void set_error(int err){
	if (error_code == ERR_NONE) {
        error_code = err;
        --tok_pos;
        error_line = peek()->line;
        ++tok_pos;
    }	
}

bool expect(TokenType t, int err) {
    if (match(t))
        return true;
    set_error(err);
    return false;
}


void add_token(TokenType type, int value, const char* text, int line) {
    tokens[tok_count].type = type;
    tokens[tok_count].value = value;
    tokens[tok_count].line = line;
    if (text) 
		strcpy(tokens[tok_count].text, text);
	else
		strcpy(tokens[tok_count].text, "EOF");
    tok_count++;
}

void wrx_lexer(char *src) {

    char *p = src;
    char buf[64];
    tok_count = 0;
    int line = 1;

    while (1) {
		if(*p == '\n'){
			line++;
			p++;
		}
		
        skip_spaces(&p, &line);
        if (*p == 0) break;

		// -------------------------------------
		// Strings
		// ------------------------------------
		if(*p == '"'){
			buf[0] = *p++; buf[1] = 0;
			add_token(TOK_QUOTE,0,buf,line);
			
			int i = 0;
			while(*p != '"' && *p != '\0')
				buf[i++] = *p++;
			buf[i] = 0;
			if(*p == '\0'){
				if(error_code == ERR_NONE){
					error_code = ERR_LEX_INVALID_CHAR;
					error_line = line;
				}
				return;
			}
			add_token(TOK_STRING,0,buf,line);
			
			buf[0] = *p++; buf[1] = 0;
			add_token(TOK_QUOTE,0,buf,line);
			continue;
		}
        // ---------------------------
        // números (texto bruto)
        // suporta: $FF, 0xFF, FFh, H'FF', 'A'
        // ---------------------------
        if (isdigit(*p) || is_hexa(p) || *p == '\'') {
            int i = 0;
			bool is_quote = (*p == '\'');
            while (*p && !isspace(*p) && !strchr("+-*/%&|^~!=<>();,[]{}", *p) || is_quote)
            {
                buf[i++] = *p++;
				if(is_quote && *p == '\''){
					buf[i++] = *p++;
					is_quote = false;
				}
            }
            buf[i] = 0;

            add_token(TOK_NUM, 0, buf, line);
            continue;
        }

        // ---------------------------
        // identificador / keyword
        // ---------------------------
        if (is_alpha(*p)) {
            int i = 0;

            while (is_alnum(*p))
                buf[i++] = *p++;
            buf[i] = 0;

            if (!strcmp(buf,"if")) 				add_token(TOK_IF, 0, buf, line);
            else if (!strcmp(buf,"else")) 		add_token(TOK_ELSE, 0, buf, line);
            else if (!strcmp(buf,"while")) 		add_token(TOK_WHILE, 0, buf, line);
            else if (!strcmp(buf, "break")) 	add_token(TOK_BREAK, 0, buf, line);
			else if (!strcmp(buf, "continue")) 	add_token(TOK_CONTINUE, 0, buf, line);
			else if (!strcmp(buf, "byte")) 		add_token(TOK_BYTE, 0, buf, line);
			else if (!strcmp(buf, "word")) 		add_token(TOK_WORD, 0, buf, line);
			else if (!strcmp(buf, "return")) 	add_token(TOK_RETURN, 0, buf, line);
			else if (!strcmp(buf, "asm"))		add_token(TOK_ASM, 0, buf, line);
			else if (!strcmp(buf, "global"))	add_token(TOK_GLOBAL, 0, buf, line);
			else if (!strcmp(buf, "local"))		add_token(TOK_LOCAL, 0, buf, line);
			else if (!strcmp(buf, "auto"))		add_token(TOK_AUTO, 0, buf, line);
            else 								add_token(TOK_IDENT,0,buf,line);

            continue;
        }

		buf[0] = *p; buf[1] = *(p+1); buf[2] = 0;
		
        // ---------------------------
        // operadores multi-char
        // ---------------------------
        if (p[0]=='=' && p[1]=='='){ add_token(TOK_EQUAL_EQUAL,0,buf,line); p+=2; continue; }
        if (p[0]=='!' && p[1]=='='){ add_token(TOK_NOT_EQUAL,0,buf,line); p+=2; continue; }
        if (p[0]=='<' && p[1]=='='){ add_token(TOK_LESS_EQ,0,buf,line); p+=2; continue; }
        if (p[0]=='>' && p[1]=='='){ add_token(TOK_GREATER_EQ,0,buf,line); p+=2; continue; }
        if (p[0]=='&' && p[1]=='&'){ add_token(TOK_AND,0,buf,line); p+=2; continue; }
        if (p[0]=='|' && p[1]=='|'){ add_token(TOK_OR,0,buf,line); p+=2; continue; }
        if (p[0]=='<' && p[1]=='<'){ add_token(TOK_SHL,0,buf,line); p+=2; continue; }
        if (p[0]=='>' && p[1]=='>'){ add_token(TOK_SHR,0,buf,line); p+=2; continue; }
        if (p[0]=='^' && p[1]=='^'){ add_token(TOK_EXP,0,buf,line); p+=2; continue; }

		if (p[0]=='+' && p[1]=='+'){
            add_token(TOK_INC, 0, buf, line);
            p += 2;
            continue;
        }

        if (p[0]=='-' && p[1]=='-'){
            add_token(TOK_DEC, 0, buf, line);
            p += 2;
            continue;
        }
        
		buf[0] = *p; buf[1] = 0;
        // ---------------------------
        // single-char
        // ---------------------------
        switch(*p){
            case '+': add_token(TOK_PLUS,0,buf,line); break;
            case '-': add_token(TOK_MINUS,0,buf,line); break;
            case '*': add_token(TOK_MUL,0,buf,line); break;
            case '/': add_token(TOK_DIV,0,buf,line); break;
            case '%': add_token(TOK_MOD,0,buf,line); break;

            case '&': add_token(TOK_AND_BIT,0,buf,line); break;
            case '|': add_token(TOK_OR_BIT,0,buf,line); break;
            case '^': add_token(TOK_XOR_BIT,0,buf,line); break;
            case '~': add_token(TOK_NOT_BIT,0,buf,line); break;
            case '!': add_token(TOK_NOT,0,buf,line); break;

            case '<': add_token(TOK_LESS,0,buf,line); break;
            case '>': add_token(TOK_GREATER,0,buf,line); break;

            case '=': add_token(TOK_ASSIGN,0,buf,line); break;

            case '(': add_token(TOK_LPAREN,0,buf,line); break;
            case ')': add_token(TOK_RPAREN,0,buf,line); break;
            case ';': add_token(TOK_SEMI,0,buf,line); break;
            case '{': add_token(TOK_LBRACE,0,buf,line); break;
			case '}': add_token(TOK_RBRACE,0,buf,line); break;
			case ',': add_token(TOK_COMMA,0,buf,line); break;
			case '[': add_token(TOK_LBRACKET,0,buf,line); break;
			case ']': add_token(TOK_RBRACKET,0,buf,line); break;
			default: {
				if(error_code == ERR_NONE){
					error_code = ERR_LEX_INVALID_CHAR;
					error_line = line;
				}
				return;
			}
        }
        p++;
    }

    add_token(TOK_EOF,0,NULL,line);
}


AST *new_num(int value) {
    AST *n = calloc(1, sizeof(AST));
    n->type = NODE_NUM;
    n->value = value;
    n->ident = NULL;
    n->left = n->right = NULL;
    return n;
}

AST *new_ident(char *name) {
	if(!name) return NULL;
    AST *n = calloc(1, sizeof(AST));
    n->type = NODE_IDENT;
    n->value = 0;
    n->ident = name;
    n->left = n->right = NULL;
    return n;
}

AST *new_string(char *value) {
	if(!value) return NULL;
    AST *n = calloc(1, sizeof(AST));
    n->type = NODE_STRING;
    n->value = 0;
    n->ident = value;
    n->left = n->right = NULL;
    return n;
}

AST *new_op(NodeType type, AST *l, AST *r) {
	if(!r) return NULL;
    AST *n = calloc(1, sizeof(AST));
    n->type = type;
    n->value = 0;
    n->ident = NULL;
    n->left = l;
    n->right = r;
    return n;
}


int parse_number(char *input) {
	const char* start = NULL;
    char *end = NULL;
    char buffer[64];
    
    int value = 0;
    int base = 10;
	int len = strcspn(input, "H");
	
    // $FF
    if (*input == '$') {
        input++;
        start = input;
        base = 16;
        value = strtol(start, &end, base);
        input = end;
    }
    // 0xFF
    else if (input[0] == '0' && (input[1] == 'x' || input[1] == 'X')) {
        input += 2;
        start = input;
        base = 16;
        value = strtol(start, &end, base);
        input = end;
    }
    // H'FF'
    else if ((input[0] == 'H' || input[0] == 'h') && input[1] == '\'') {
        input += 2;
        base = 16;
        len = strcspn(input, "'");
        memcpy(buffer, input, len);
        buffer[len] = '\0';
        start = buffer;
        input += len + 1;
        value = strtol(start, &end, base);
    }
    // FFh
	else if(*(input + len) == 'H' || *(input + len) == 'h'){
    	base = 16;
    	memcpy(buffer, input, len);
    	buffer[len] = '\0';
    	start = buffer;
    	input += len + 1;
    	value = strtol(start, &end, base);
	}
	// 'A'
	else if(*input == '\''){
			input++;
			value = (int)*input;
			input += 2;
 	}
 	// 10
	else{
		value = strtol(input, &end, base);
		input = end;
	}
	
    return value;
}


AST *parse_primary() {
    Token *t = peek();

    if(tokens[tok_pos - 1].type != TOK_RPAREN){
    	if (match(TOK_LPAREN)) {
	        AST *n = parse_expression();
	        match(TOK_RPAREN);
	        
	            // Se houver outro "(", temos uma possível
			    // chamada da expressão entre parênteses.
			    if (match(TOK_LPAREN)) {
			        AST *call = calloc(1, sizeof(AST));
			
			        call->type = NODE_CALL;
			        call->ident = strdup("(");
			        call->left = n;  // Preserva o destino da chamada
			
			        // Aqui, processe os argumentos até o TOK_RPAREN,
			        // usando a mesma lógica já existente para NODE_CALL.
			        if(!expect(TOK_RPAREN, ERR_EXPECT_RPAREN)) return NULL;
			
			        return call;
			    }
    
	        return n;
    	}
	}
	
	bool num_addr = (t->type == TOK_NUM && tokens[tok_pos + 1].type == TOK_LPAREN) ||
					(t->type == TOK_LPAREN && tokens[tok_pos - 1].type == TOK_RPAREN);
					
	if (match(TOK_IDENT) || num_addr) {
	    char *name = strdup(t->text);
	    
	    bool is_num = false;
	    if(t->type == TOK_NUM)
	    	is_num = match(TOK_NUM);
		
	    // chamada?
	    if (match(TOK_LPAREN)) {
	        AST *call = calloc(1, sizeof(AST));
	        call->type = NODE_CALL;
	        call->ident = name;
	        call->value = is_num;
	
	        call->args = NULL;
	        call->arg_types = NULL;
	        call->arg_count = 0;
	        call->arg_bytes = 0;
	
	        // argumentos
	        if (!match(TOK_RPAREN)) {
	        	int i = 0;
	        	int param_size = TYPE_BYTE;
	        	int arg_size = TYPE_BYTE;
	        	int func_idx = find_function(name);
	        	Function *func = &functab[func_idx];
	        	
	            while (1) {
	            	arg_size = TYPE_BYTE;
	                AST *arg = parse_expression();
	                if (!arg) return NULL;
					
	                call->args = realloc(call->args,
	                    sizeof(AST*) * (call->arg_count + 1));
	
	                call->args[call->arg_count++] = arg;
					param_size = (i < func->param_count) ? func->param_types[i] : TYPE_BYTE;
						
	                if(arg->type == NODE_IDENT){
		                int var_idx = find_vars(arg->ident);
		                if(var_idx != -1)
		                	arg_size = scope_var->var[var_idx].type;
					}else if(arg->type == NODE_CALL){
						int func_idx = find_function(arg->ident);
						if(func_idx != -1)
							arg_size = functab[func_idx].ret_type;
					}else if(arg->type == NODE_NUM){
						//arg_size = (arg->value > 255) ? TYPE_WORD : TYPE_BYTE;
						if(param_size == TYPE_BYTE && arg->value > 255){
					        set_error(ERR_IMCOMPATIBLE_TYPE);
					        return NULL;
					    }
					
					    if(param_size == TYPE_WORD && arg->value > 65535){
					        set_error(ERR_IMCOMPATIBLE_TYPE);
					        return NULL;
					    }
					
					    arg_size = param_size;
					}else if(arg->type == NODE_STRING){
					    arg_size = TYPE_WORD;
					}else if(arg->type == NODE_ADDRESS){
						    arg_size = (i < func->param_count && func->param_modes[i] == PARAM_SCOPE_LOCAL)
						                    ? TYPE_BYTE
						                    : TYPE_WORD;
							
							// Infere o tipo do conteúdo apontado.
							if(i < func->param_count &&
							   (func->param_modes[i] == PARAM_SCOPE_GLOBAL ||
							    func->param_modes[i] == PARAM_SCOPE_LOCAL ||
							    (func->param_modes[i] == PARAM_SCOPE_AUTO &&
							     func->param_types[i] == TYPE_WORD)) &&
							   func->pointee_types[i] == 0 &&
							   arg->right &&
							   arg->right->type == NODE_IDENT &&
							   arg->right->ident){
							
							    int pointee_var = find_vars(arg->right->ident);
							
							    if(pointee_var != -1){
							
							        // Mantém as restrições específicas do AUTO.
							        if(func->param_modes[i] == PARAM_SCOPE_AUTO){
							
							            if(!scope_var->var[pointee_var].is_array &&
							               (scope_var->var[pointee_var].scope == GLOBAL ||
							                scope_var->var[pointee_var].scope == LOCAL)){
							
							                //func->pointee_types[i] = scope_var->var[pointee_var].type;
							                func->pointee_types[i] = scope_var->var[pointee_var].is_string
        															? TYPE_BYTE
        															: scope_var->var[pointee_var].type;
							            }
							
							        }else{
							
							            // Mantém o comportamento anterior de GLOBAL e LOCAL.
							            //func->pointee_types[i] = scope_var->var[pointee_var].type;
							            func->pointee_types[i] = scope_var->var[pointee_var].is_string
        															? TYPE_BYTE
        															: scope_var->var[pointee_var].type;
							        }
							    }
							}
							
						}else if(
							arg->type == NODE_POINTER || ((arg->type >= NODE_ADD && arg->type <= NODE_SHT_RIGHT) ||
	                		arg->type == NODE_OR || arg->type == NODE_AND || arg->type == NODE_MOD ||
							arg->type == NODE_NOT || arg->type == NODE_NEG)
							)
					{
						//arg_size = param_size;	// CHANGE
						pointer_read_width = 1;
						expression_width = infer_eval_width(arg);
						infer_pointer_reads(arg, expression_width);
						arg_size = expression_width;
					}
					
					// TESTING FOR %W PARAMETER FOR PRINT
					if(param_size == TYPE_WORD && arg_size == TYPE_BYTE){
						set_error(ERR_IMCOMPATIBLE_TYPE);
						return NULL;
					}
					//else{
					//	call->arg_bytes += arg_size;	
					//}
					call->arg_types = realloc(call->arg_types, sizeof(VarType) * call->arg_count);
					call->arg_types[call->arg_count - 1] = arg_size;
					call->arg_bytes += arg_size;
					i++;
					
	                if (match(TOK_RPAREN))
	                    break;
	
	                if(!expect(TOK_COMMA, ERR_UNEXPECTED_TOKEN)) return NULL;
	            }
	        }
	
			// Provavelmente mudar de local
			/*
			if (!is_num) {
	            int func_idx = find_function(name);
	
	            if (func_idx != -1) {
	                Function *func = &functab[func_idx];
	
	                call->arg_bytes = 0;
	
	                int count = call->arg_count;
	                if (count > func->param_count)
	                    count = func->param_count;
	
	                for (int i = 0; i < count; i++) {
	                    call->arg_bytes += func->param_types[i];
	                }
	            }
        	}
			*/				
        
	        return call;
	    }
	
		/*
	    // variável normal
	    if (find_vars(name) == -1) {
	        if(find_function(name) == -1){
	        	error_code = ERR_UNDECLARED_VARIABLE;
		        error_line = t->line;
		        --tok_pos;
		        return NULL;
			}
	    }
	
	    return new_ident(name);
	    */
	    
		// Variável normal ou acesso indexado.
		int var = find_vars(name);
		Scope *array_scope = scope_var;
		
		if (var == -1) {
		    if(find_function(name) == -1){
		        error_code = ERR_UNDECLARED_VARIABLE;
		        error_line = t->line;
		        --tok_pos;
		        return NULL;
		    }
		}
		
		// Verifica se existe acesso por índice.
		if(match(TOK_LBRACKET)) {
		
		    // Somente vetores podem utilizar [].
		    if(var == -1 || !array_scope->var[var].is_array) {
		        set_error(ERR_UNEXPECTED_TOKEN);
		        return NULL;
		    }
		
		    // Lê a expressão do índice.
		    AST *index = parse_expression();
		
		    if(!index) {
		        set_error(ERR_EXPECT_EXPR);
		        return NULL;
		    }
		
		    if(!expect(TOK_RBRACKET, ERR_UNEXPECTED_TOKEN))
		        return NULL;
		
		    // Recupera o tipo do elemento.
		    VarType element_type = array_scope->var[var].type;
		
		    // WORD utiliza índice multiplicado por dois.
		    AST *offset = index;
		
		    if(element_type == TYPE_WORD) {
		        offset = new_op(
		            NODE_SHT_LEFT,
		            index,
		            new_num(1)
		        );
		
		        if(!offset)
		            return NULL;
		    }
		
		    // &vetor
		    AST *address = new_op(
		        NODE_ADDRESS,
		        NULL,
		        new_ident(name)
		    );
		
		    if(!address)
		        return NULL;
		
		    // &vetor + índice
		    AST *sum = new_op(
		        NODE_ADD,
		        address,
		        offset
		    );
		
		    if(!sum)
		        return NULL;
		
		    // *(&vetor + índice)
		    AST *access = new_op(
		        NODE_POINTER,
		        NULL,
		        sum
		    );
		
		    if(!access)
		        return NULL;
		
		    // Guarda o tipo do elemento no próprio acesso.
		    access->value = element_type;
		
		    return access;
		}
		
		return new_ident(name);

	}

    if (match(TOK_NUM)){
    	t->value = parse_number(t->text);
    	return new_num(t->value);
	}
	
	if(match(TOK_QUOTE)){
		char* str = strdup(peek()->text);
		match(TOK_STRING);
		match(TOK_QUOTE);
		return new_string(str);
	}
        
    return NULL;
}

AST *parse_postfix(){

    AST *node = parse_primary();

    if(!node)
        return NULL;

    while(1){

        if(match(TOK_INC)){

            AST *op = calloc(1, sizeof(AST));

            op->type = NODE_INC;
            op->value = 0; // Pós-fixo
            op->left = node;

            node = op;
        }
        else if(match(TOK_DEC)){

            AST *op = calloc(1, sizeof(AST));

            op->type = NODE_DEC;
            op->value = 0; // Pós-fixo
            op->left = node;

            node = op;
        }
        else{
            break;
        }
    }

    return node;
}

AST *parse_unary() {
	
    if(match(TOK_INC)){

        AST *op = calloc(1, sizeof(AST));

        op->type = NODE_INC;
        op->value = 1; // Prefixo
        op->left = parse_unary();

        return op;
    }

    if(match(TOK_DEC)){

        AST *op = calloc(1, sizeof(AST));

        op->type = NODE_DEC;
        op->value = 1; // Prefixo
        op->left = parse_unary();

        return op;
    }
    
	if (match(TOK_MUL))
        return new_op(NODE_POINTER, NULL, parse_unary());
        
    if (match(TOK_AND_BIT))
        return new_op(NODE_ADDRESS, NULL, parse_unary());
        
    if (match(TOK_NOT_BIT))
        return new_op(NODE_NOT_BIT, NULL, parse_unary());

    if (match(TOK_NOT))
        return new_op(NODE_NOT, NULL, parse_unary());
    
	if (match(TOK_MINUS))
        return new_op(NODE_NEG, NULL, parse_unary());

    return parse_postfix();
}

AST *parse_mul() {
    AST *node = parse_unary();
    if(!node) return NULL;

    while (1) {
        if (match(TOK_EXP))
            node = new_op(NODE_EXP, node, parse_unary());

        else if (match(TOK_MUL))
            node = new_op(NODE_MUL, node, parse_unary());

        else if (match(TOK_DIV))
            node = new_op(NODE_DIV, node, parse_unary());

        else if (match(TOK_MOD))
            node = new_op(NODE_MOD, node, parse_unary());

        else if (match(TOK_SHL))
            node = new_op(NODE_SHT_LEFT, node, parse_unary());

        else if (match(TOK_SHR))
            node = new_op(NODE_SHT_RIGHT, node, parse_unary());

        else if (match(TOK_AND_BIT))
            node = new_op(NODE_AND_BIT, node, parse_unary());

        else
            break;
    }

    return node;
}

AST *parse_add() {
    AST *node = parse_mul();
	if(!node) return NULL;
	
    while (1) {
        if (match(TOK_PLUS))
            node = new_op(NODE_ADD, node, parse_mul());

        else if (match(TOK_MINUS))
            node = new_op(NODE_SUB, node, parse_mul());

        else if (match(TOK_OR_BIT))
            node = new_op(NODE_OR_BIT, node, parse_mul());

        else if (match(TOK_XOR_BIT))
            node = new_op(NODE_XOR_BIT, node, parse_mul());

        else
            break;
    }

    return node;
}

AST *parse_relational() {
    AST *node = parse_add();
	if(!node) return NULL;
	
    while (1) {
        if (match(TOK_EQUAL_EQUAL))
            node = new_op(NODE_EQUAL, node, parse_add());

        else if (match(TOK_NOT_EQUAL))
            node = new_op(NODE_DIFF, node, parse_add());

        else if (match(TOK_LESS_EQ))
            node = new_op(NODE_LESS_EQ, node, parse_add());

        else if (match(TOK_GREATER_EQ))
            node = new_op(NODE_GREAT_EQ, node, parse_add());

        else if (match(TOK_LESS))
            node = new_op(NODE_LESS, node, parse_add());

        else if (match(TOK_GREATER))
            node = new_op(NODE_GREAT, node, parse_add());

        else
            break;
    }

    return node;
}

AST *parse_logical_and() {
    AST *node = parse_relational();
	if(!node) return NULL;
	
    while (match(TOK_AND))
        node = new_op(NODE_AND, node, parse_relational());

    return node;
}

AST *parse_logical_or() {
    AST *node = parse_logical_and();
    if(!node) return NULL;

    while (match(TOK_OR))
        node = new_op(NODE_OR, node, parse_logical_and());

    return node;
}

AST *parse_assign() {
    AST *node = parse_logical_or();
    if(!node) return NULL;

    if (match(TOK_ASSIGN))
		node = new_op(NODE_ASSIGN, node, parse_assign());

    return node;
}

AST *parse_expression() {
    return parse_assign();
}

Stmt* parse_block() {
    Stmt *head = NULL;
    Stmt **curr = &head;

    while (peek()->type != TOK_RBRACE &&
           peek()->type != TOK_EOF)
    {
        *curr = parse_statement();
        if(*curr == NULL)	return NULL;
        
        while ((*curr)->next)
            curr = &((*curr)->next);
        curr = &((*curr)->next);
    }

    if(!expect(TOK_RBRACE, ERR_EXPECT_RBRACE))	return NULL;
    return head;
}

Stmt* parse_if() {
    expect(TOK_IF, ERR_UNEXPECTED_TOKEN);
    if (!expect(TOK_LPAREN, ERR_EXPECT_LPAREN))	return NULL;
    
	AST *cond = parse_expression();
	if (!cond) {
		if (error_code == ERR_NONE) {
        	error_code = ERR_EXPECT_EXPR;
        	error_line = peek()->line;
    	}
    	return NULL;
	}
    
	if (!expect(TOK_RPAREN, ERR_EXPECT_RPAREN))	return NULL;

	int previous_stack_i = stack_i;
	enter_scope(PARSER, STMT_IF);
    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_IF;
    s->expr = cond;
    s->then_branch = parse_statement();
    if(!s->then_branch){
    	if(error_code == ERR_NONE){
    		error_code = ERR_EXPECT_STMT;
    		error_line = peek()->line;
    		--tok_pos;
		}
    	return NULL;
	}
	leave_scope();
	stack_i = previous_stack_i;

    if (match(TOK_ELSE)){
    	int previous_stack_i = stack_i;
    	enter_scope(PARSER, STMT_IF);
    	 s->else_branch = parse_statement();
    	 if(!s->else_branch){
	    	if(error_code == ERR_NONE){
	    		error_code = ERR_EXPECT_STMT;
	    		error_line = peek()->line;
			}
	    	return NULL;
		}
		leave_scope();
		stack_i = previous_stack_i;
	}
    else
        s->else_branch = NULL;

	s->next = NULL;
    return s;
}


Stmt* parse_while() {
    expect(TOK_WHILE, ERR_UNEXPECTED_TOKEN);
    if(!expect(TOK_LPAREN, ERR_EXPECT_LPAREN)) return NULL;
    
    AST *cond = parse_expression();
    
    if(!expect(TOK_RPAREN, ERR_EXPECT_RPAREN)) return NULL;

	int previous_stack_i = stack_i;
	enter_scope(PARSER, STMT_WHILE);
    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_WHILE;
    s->expr = cond;
    s->body = parse_statement();
    if(!s->body)
    	if(!expect(TOK_SEMI, ERR_EXPECT_SEMI)) return NULL;
    leave_scope();
    stack_i = previous_stack_i;
    
    s->next = NULL;
    return s;
}

Stmt* parse_break() {
    expect(TOK_BREAK, ERR_UNEXPECTED_TOKEN);
    if(!expect(TOK_SEMI, ERR_EXPECT_SEMI)) return NULL;

    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_BREAK;
    s->expr = NULL;
    s->next = NULL;
    return s;
}

Stmt* parse_continue() {
    expect(TOK_CONTINUE, ERR_UNEXPECTED_TOKEN);
    if(!expect(TOK_SEMI, ERR_EXPECT_SEMI)) return NULL;

    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_CONTINUE;
    s->expr = NULL;
    s->next = NULL;
    return s;
}

Stmt* parse_return() {
    expect(TOK_RETURN, ERR_UNEXPECTED_TOKEN);

    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_RETURN;
    s->expr = parse_expression();
    s->next = NULL;
    
    if(!expect(TOK_SEMI, ERR_EXPECT_SEMI)) 
		return NULL;
    return s;
}

Stmt* parse_asm() {
    expect(TOK_ASM, ERR_UNEXPECTED_TOKEN);

    if (!expect(TOK_LBRACE, ERR_EXPECT_LBRACE))
        return NULL;

    Stmt *head = NULL;
    Stmt **curr = &head;

    while (peek()->type != TOK_RBRACE &&
           peek()->type != TOK_EOF)
    {
        Stmt *node = calloc(1, sizeof(Stmt));

        node->type = STMT_ASM;
        node->expr = parse_expression();
        node->next = NULL;

        if (!node->expr) {
            free(node);
            return NULL;
        }

        *curr = node;
        curr = &node->next;

        if (match(TOK_RBRACE))
            break;

        if (!expect(TOK_COMMA, ERR_UNEXPECTED_TOKEN))
            return NULL;
    }

	/*
	printf("\n=== LISTA ASM ===\n");
	
	Stmt *debug = head;
	
	while (debug) {
	    printf("NODE: %p | expr: %p | text: %s | next: %p\n",
	           (void*)debug,
	           (void*)debug->expr,
	           debug->expr ? debug->expr->ident : "NULL",
	           (void*)debug->next);
	
	    debug = debug->next;
	}
	
	printf("=================\n\n");
	*/
    return head;
}

/*
Stmt* parse_declaration() {
    VarType type;
    StmtType stType = current_scope->type;
    ScopeType scope = (stType == STMT_WHILE || stType == STMT_IF || stType == STMT_FUNCTION)
						? LOCAL
						: GLOBAL;

    if (match(TOK_BYTE))
        type = TYPE_BYTE;
    else if (match(TOK_WORD))
        type = TYPE_WORD;
    else
        return NULL; // segurança

    // identificador obrigatório
    Token *t = peek();
    if (!expect(TOK_IDENT, ERR_UNEXPECTED_TOKEN))
        return NULL;

    char *name = strdup(t->text);
    int array_size = 1;
    bool is_array = false;
    
    if(match(TOK_LBRACKET)){
    	AST *size_expr = parse_expression();
		bool valid_size = true;
		
		if(!size_expr)	return NULL;
		
		array_size = eval(size_expr, &valid_size);
		
		if(!valid_size || array_size <= 0){
			set_error(ERR_UNEXPECTED_TOKEN);
			return NULL;
		}
		
		if(!expect(TOK_RBRACKET, ERR_UNEXPECTED_TOKEN))
			return NULL;
			
		is_array = true;
	}
	
	int total_size = array_size * type;
	stack_i = (scope != GLOBAL) ? stack_i + type : 0;
	
    // adiciona na tabela de símbolos
    if(!add_var(name, type, scope, stack_i))	
		return NULL;
		
	int var = find_local_var(name);
	
	current_scope->var[var].array_size = array_size;
	current_scope->var[var].is_array = is_array;
	
    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_DECL;
    s->ident = name;
    s->vtype = type;
    s->expr = NULL;
    s->next = NULL;
    s->array_size = array_size;
	s->is_array = is_array;
    
    // Inicialização opcional.
	if(match(TOK_ASSIGN)) {
	
	    // Vetores utilizam inicialização entre chaves.
	    if(is_array) {
	
	        if(!expect(TOK_LBRACE, ERR_UNEXPECTED_TOKEN))
	            return NULL;
	
	        s->expr = parse_expression();
	
	        if(!s->expr) {
	            set_error(ERR_EXPECT_EXPR);
	            return NULL;
	        }
	
	        if(!expect(TOK_RBRACE, ERR_UNEXPECTED_TOKEN))
	            return NULL;
	
	    }else{
	
	        s->expr = parse_expression();
	
	        if(!s->expr) {
	            set_error(ERR_EXPECT_EXPR);
	            return NULL;
	        }
	    }
	}
    
	if(peek()->type != TOK_LPAREN)
    	if (!expect(TOK_SEMI, ERR_EXPECT_SEMI))
        	return NULL;

    return s;
}
*/


Stmt* parse_declaration() {
    VarType type;

    StmtType stType = current_scope->type;

    ScopeType scope =
        (stType == STMT_WHILE ||
         stType == STMT_IF ||
         stType == STMT_FUNCTION)
        ? LOCAL
        : GLOBAL;

    if(match(TOK_BYTE))
        type = TYPE_BYTE;
    else if(match(TOK_WORD))
        type = TYPE_WORD;
    else
        return NULL;

    Token *t = peek();

    if(!expect(TOK_IDENT, ERR_UNEXPECTED_TOKEN))
        return NULL;

    char *name = strdup(t->text);

    int array_size = 1;
    bool is_array = false;
    bool infer_array_size = false;

    // -------------------------------------------------
    // Declaração do vetor
    // -------------------------------------------------

    if(match(TOK_LBRACKET)) {

        is_array = true;

        // Permite: byte numeros[] = {...}
        if(match(TOK_RBRACKET)) {

            infer_array_size = true;
            array_size = 0;

        } else {

            AST *size_expr = parse_expression();

            bool valid_size = true;

            if(!size_expr)
                return NULL;

            array_size = eval(size_expr, &valid_size);

            if(!valid_size || array_size <= 0) {
                set_error(ERR_UNEXPECTED_TOKEN);
                return NULL;
            }

            if(!expect(TOK_RBRACKET, ERR_UNEXPECTED_TOKEN))
                return NULL;
        }
    }

    // -------------------------------------------------
    // Criação da declaração
    // -------------------------------------------------

    Stmt *s = calloc(1, sizeof(Stmt));

    s->type = STMT_DECL;
    s->ident = name;
    s->vtype = type;
    s->expr = NULL;
    s->next = NULL;

    s->array_size = array_size;
    s->is_array = is_array;

    s->array_values = NULL;
    s->array_count = 0;

    // -------------------------------------------------
    // Adiciona a variável à tabela de símbolos
    // -------------------------------------------------

    //int previous_stack_i = stack_i;

    int total_size = array_size * type;
	stack_i = (scope != GLOBAL) ? stack_i + type : 0;
	
    if(!add_var(name, type, scope, stack_i))
        return NULL;

    int var = find_local_var(name);

    current_scope->var[var].array_size = array_size;
    current_scope->var[var].is_array = is_array;

    // -------------------------------------------------
    // Inicialização
    // -------------------------------------------------

    if(match(TOK_ASSIGN)) {

        if(is_array) {

            if(!expect(TOK_LBRACE, ERR_UNEXPECTED_TOKEN))
                return NULL;

            // Lê a sequência de elementos.
            while(1) {

                AST *value = parse_expression();

                if(!value) {
                    set_error(ERR_EXPECT_EXPR);
                    return NULL;
                }

                s->array_values = realloc(
                    s->array_values,
                    sizeof(AST*) * (s->array_count + 1)
                );

                s->array_values[s->array_count++] = value;

                if(match(TOK_RBRACE))
                    break;

                if(!expect(TOK_COMMA, ERR_UNEXPECTED_TOKEN))
                    return NULL;
            }

            // A quantidade é inferida pelos elementos.
            if(infer_array_size) {

                if(s->array_count <= 0) {
                    set_error(ERR_UNEXPECTED_TOKEN);
                    return NULL;
                }

                array_size = s->array_count;

                s->array_size = array_size;

                current_scope->var[var].array_size = array_size;

                total_size = array_size * type;

                // Ajusta a reserva da pilha para vetores locais.
                /*
                if(scope != GLOBAL) {
                    stack_i = previous_stack_i + total_size;
                    current_scope->var[var].addr = stack_i;
                }
                */
            }

            // Não permite mais elementos do que a capacidade.
            if(s->array_count > array_size) {
                set_error(ERR_UNEXPECTED_TOKEN);
                return NULL;
            }

        } else {

            s->expr = parse_expression();

            if(!s->expr) {
                set_error(ERR_EXPECT_EXPR);
                return NULL;
            }
        
        	current_scope->var[var].is_string = (s->expr->type == NODE_STRING);
        }
    }
    else if(is_array && infer_array_size) {

        // [] precisa obrigatoriamente de uma lista inicializadora.
        set_error(ERR_UNEXPECTED_TOKEN);
        return NULL;
    }

    // Atualiza os dados finais da declaração.
    s->array_size = array_size;
    s->is_array = is_array;

    current_scope->var[var].array_size = array_size;
    current_scope->var[var].is_array = is_array;

    if(peek()->type != TOK_LPAREN) {
        if(!expect(TOK_SEMI, ERR_EXPECT_SEMI))
            return NULL;
    }
    
    // Reserva os bytes restantes do vetor no controle dos offsets locais.
	if(scope != GLOBAL && is_array)
	    stack_i += total_size - type;

    return s;
}


Stmt* parse_function() {

    VarType ret;

    if (match(TOK_BYTE)) ret = TYPE_BYTE;
    else match(TOK_WORD), ret = TYPE_WORD;

    Token *t = peek();
    expect(TOK_IDENT, ERR_UNEXPECTED_TOKEN);
    char *name = strdup(t->text);

    expect(TOK_LPAREN, ERR_EXPECT_LPAREN);

	stack_i = 0;
    int param_count = 0;
    VarType param_types[MAX_PARAMS]; // CHANGE
    ParamScopeMode param_modes[MAX_PARAMS];
    bool param_explicit_global[MAX_PARAMS];
    
	enter_scope(PARSER, STMT_FUNCTION);
	
    if (!match(TOK_RPAREN)) {
    	int param_i = 4;
        while (1) {

            ParamScopeMode param_mode = PARAM_SCOPE_GLOBAL;
            bool explicit_global = false;

			if(match(TOK_AUTO)){
				param_mode = PARAM_SCOPE_AUTO;
			}if(match(TOK_GLOBAL)){
				param_mode = PARAM_SCOPE_GLOBAL;
				explicit_global = true;	
			}else if(match(TOK_LOCAL)){
				param_mode = PARAM_SCOPE_LOCAL;	
			}
			
			VarType ptype;
			if(match(TOK_BYTE))
			    ptype = TYPE_BYTE;
			else if(match(TOK_WORD))
			    ptype = TYPE_WORD;
			else
			    return NULL;
			
			if((explicit_global && ptype != TYPE_WORD) ||
			   (param_mode == PARAM_SCOPE_LOCAL  && ptype != TYPE_BYTE) ||
   			   (param_mode == PARAM_SCOPE_AUTO   && ptype != TYPE_WORD)){
			    set_error(ERR_IMCOMPATIBLE_TYPE);
			    return NULL;
			}

            Token *pt = peek();
            expect(TOK_IDENT, ERR_UNEXPECTED_TOKEN);
			
			// CHANGE
			if (param_count >= MAX_PARAMS) {
			    printf("[error] too many parameters in function '%s'\n", name);
			    return NULL;
			}
			

			char* varname = strdup(pt->text);
            if(!add_var(varname, ptype, PARAM, param_i)) 
				return NULL;
				
            current_scope->var[current_scope->vars - 1].param_mode = param_mode;
			param_types[param_count] = ptype; // CHANGE
            param_modes[param_count] = param_mode;
            param_explicit_global[param_count] = explicit_global;
            
			param_count++;
            param_i += ptype;

            if (match(TOK_RPAREN))
                break;

            expect(TOK_COMMA, ERR_UNEXPECTED_TOKEN);
        }
    }
	
	
    //add_function(name, ret, param_count);
    
    // CHANGE
	if (!add_function(name, ret, param_count, param_types, param_modes, param_explicit_global))
    	return NULL;

    //expect(TOK_LBRACE, ERR_EXPECT_LBRACE);
    
	func_decl = true;
	Stmt *s = calloc(1, sizeof(Stmt));
	s->type = STMT_FUNCTION;
	s->func_name = name;
	s->func_body = parse_statement();
	func_decl = false;
	leave_scope();
	stack_i = 0;
	return s;
}



Stmt* parse_expr_stmt() {
    Stmt *s = calloc(1, sizeof(Stmt));
    s->type = STMT_EXPR;
    s->expr = parse_expression();
    if (!s->expr) return NULL;
    s->next = NULL;
    
    if(peek()->type != TOK_LPAREN)
		if(!expect(TOK_SEMI, ERR_EXPECT_SEMI)) 
			return NULL;
    
    return s;
}

Stmt* parse_statement() {
	if (peek()->type == TOK_LBRACE) {
        match(TOK_LBRACE);
        return parse_block();
    }

    if (peek()->type == TOK_BYTE || peek()->type == TOK_WORD)
        return parse_declaration();
    
    if (peek()->type == TOK_IF)
        return parse_if();

    if (peek()->type == TOK_WHILE)
        return parse_while();
        
    if (peek()->type == TOK_BREAK)
        return parse_break();

    if (peek()->type == TOK_CONTINUE)
        return parse_continue();
        
    if(peek()->type == TOK_RETURN)
    	return parse_return();
    
    if(peek()->type == TOK_ASM)
    	return parse_asm();

    return parse_expr_stmt();
}

void rx_idc_config(int rx){
	EMIT_CODE(" STD 0x%02X\r\n", (1 << 6) | ((rx & 0x07) << 3) | (rx & 0x07));
	EMIT_CODE(" IDC\r\n");
}

int optimizer(AST *expr, bool is_assign){
	bool st = true;
	bool isnull = (expr->left) ? !expr->left->ident : false;
	int result = eval(expr, &st);
	if(st && isnull)
		EMIT_CODE(" STD 0x%03X\r\n", result);
	else
		return gen(expr, is_assign, 0);
	return 1;
}

void operate_high_part(int rx, int type){
	bool is_add = type == NODE_ADD;
	bool is_sub = type == NODE_SUB;
	bool is_bitwise = 	type == NODE_AND_BIT || type == NODE_OR_BIT ||
					 	type == NODE_XOR_BIT || type == NODE_NOT_BIT;
	
	if((is_add || is_sub) && expression_width == WIDTH_WORD){ //&& word_decl trocado para pointer_read_width
		
		if(is_add){
			EMIT_CODE(" JC @+10\r\n");	
		}else{
			EMIT_CODE(" JC @+4\r\n");
			EMIT_CODE(" JP @+10\r\n");
		}
		
		EMIT_CODE(" LD R%d\r\n", rx);
		EMIT_CODE(" POPD\r\n");
		
		if(type == NODE_ADD || type == NODE_SUB){
	        EMIT_CODE(" POP R%d\r\n", ++rx);
	    	EMIT_CODE(" %s R%d\r\n", math_operation[type], rx--);        
        }
        
		EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" STL R%d\r\n", rx);	
		if(type == NODE_ADD)
			EMIT_CODE(" JP @+12\r\n");
		else
			EMIT_CODE(" JP @+21\r\n");
		
		EMIT_CODE(" LD R%d\r\n", rx);
		EMIT_CODE(" STD 0x80\r\n");
		EMIT_CODE(" IDC\r\n");
		EMIT_CODE(" POPD\r\n");
		
		(is_add) ? EMIT_CODE(" INCR\r\n") : EMIT_CODE(" DECR\r\n");
		
		if(type == NODE_ADD || type == NODE_SUB){
			if(type == NODE_SUB){
				EMIT_CODE(" JC @+4\r\n");
				EMIT_CODE(" JP @+6\r\n");
				EMIT_CODE(" POP R%d\r\n", ++rx);
    			EMIT_CODE(" %s R%d\r\n", math_operation[type], rx--);
    			EMIT_CODE(" JP @+5\r\n");
    			EMIT_CODE(" POP R%d\r\n", ++rx);
    			EMIT_CODE(" %s R%d\r\n", math_operation[type], rx--);
    			EMIT_CODE(" DC\r\n");
			}else{
				EMIT_CODE(" POP R%d\r\n", ++rx);
    			EMIT_CODE(" %s R%d\r\n", math_operation[type], rx--);	
			}       
        }
		
		EMIT_CODE(" PUSHD\r\n");
		EMIT_CODE(" STL R%d\r\n", rx);	
	}
	
	else if(is_bitwise && expression_width == WIDTH_WORD){
		EMIT_CODE(" LD R%d\r\n", rx);
		if(type != NODE_NOT_BIT){
			EMIT_CODE(" POPD\r\n");
			EMIT_CODE(" POP R%d\r\n", ++rx);
	    	EMIT_CODE(" %s R%d\r\n", math_operation[type], rx--);	
		}else{
			EMIT_CODE(" POP R%d\r\n", ++rx);
	    	EMIT_CODE(" %s R%d\r\n", math_operation[type], rx--);
		}
		EMIT_CODE(" PUSHD\r\n");
		EMIT_CODE(" STL R%d\r\n", rx);
	}
}

void gen_push_num_16(int value){
	EMIT_CODE(" STD 0x%02X\r\n", (value >> 8) & 0xFF);
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STD 0x%02X\r\n", value & 0xFF);
}

void gen_push_reg_16(int rx_0, int rx_1){
	EMIT_CODE(" STL R%d\r\n", rx_0);
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STL R%d\r\n", rx_1);
}

void operate_mul_word(int rx){
    if(rx == 0){
        // O caso R0 é especial porque MUL sempre sobrescreve R0.

        // Preserva o byte baixo do produto.
        EMIT_CODE(" LD R4\r\n");

        // Preserva o byte alto do produto inicial.
        EMIT_CODE(" STL R0\r\n");
        EMIT_CODE(" LD R5\r\n");

        // AH * BL
        EMIT_CODE(" STL R2\r\n");
        EMIT_CODE(" MUL R3\r\n");
        EMIT_CODE(" ADD R5\r\n");
        EMIT_CODE(" LD R5\r\n");

        // AL * BH
        EMIT_CODE(" POPD\r\n");
        EMIT_CODE(" MUL R1\r\n");
        EMIT_CODE(" ADD R5\r\n");

        // Restaura o formato WORD: alto na pilha, baixo em DR.
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" STL R4\r\n");

    }else{
        // Preserva o byte baixo do produto.
        EMIT_CODE(" LD R%d\r\n", rx + 2);

        // Preserva o byte alto do produto inicial.
        EMIT_CODE(" STL R0\r\n");
        EMIT_CODE(" LD R%d\r\n", rx + 3);

        // AH * BL
        EMIT_CODE(" POPD\r\n");
        EMIT_CODE(" MUL R%d\r\n", rx);
        EMIT_CODE(" ADD R%d\r\n", rx + 3);
        EMIT_CODE(" LD R%d\r\n", rx + 3);

        // AL * BH
        EMIT_CODE(" POPD\r\n");
        EMIT_CODE(" MUL R%d\r\n", rx + 1);
        EMIT_CODE(" ADD R%d\r\n", rx + 3);

        // Restaura o formato WORD.
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" STL R%d\r\n", rx + 2);
    }
}

/*
	OPERANDOS DA DIVISÃO
	-- Dividendo --
	R1 = AL
	R2 = AH

	-- Divisor --
	R6 = BH (vai pra pilha)
	R3 = BL
*/
//void operate_div_word(bool mod){
void emit_div_word_routine(void){

    bool old_func_decl = func_decl;
    ExprWidth old_width = expression_width;

    // Garante que todo o código seja enviado ao buffer de funções.
    func_decl = true;
    expression_width = WIDTH_WORD;

    EMIT_CODE("\r\n_wrx_div:\r\n");
    
    EMIT_CODE(" PUSHB\r\n");
	EMIT_CODE(" PUSHS\r\n");
	EMIT_CODE(" POPB\r\n");

    EMIT_CODE(" STD 16\r\n");	// 16 iterações
    EMIT_CODE(" LD R7\r\n");
    	
    // INICIALIZAÇÃO - Definir bit<7-0> de isolamento do quociente
    EMIT_CODE(" STD 0x80\r\n");
    EMIT_CODE(" LD R0\r\n");
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" PUSH R6\r\n");
    EMIT_CODE(" CDR\r\n");
    EMIT_CODE(" LD R6\r\n");
    EMIT_CODE(" PUSH R6\r\n");
    EMIT_CODE(" PUSH R6\r\n");
    	
    // INÍCIO DO LOOP - Isola bit da parte alta (R2) e parte baixa (R1)
    EMIT_CODE(" STL R0\r\n");
    EMIT_CODE(" AND R2\r\n");
    EMIT_CODE(" JZ @+4\r\n");
    EMIT_CODE(" STD 1\r\n");
    EMIT_CODE(" LD R0\r\n");
    	
    // DESLOCAMENTO - Desloca entrada A e integra bit isolado
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" SHL 1\r\n");
    EMIT_CODE(" OR R0\r\n");
    EMIT_CODE(" LD R4\r\n");
    EMIT_CODE(" JC @+5\r\n");
    EMIT_CODE(" CDR\r\n");
    EMIT_CODE(" JP @+4\r\n");
    EMIT_CODE(" STD 1\r\n");
    EMIT_CODE(" LD R0\r\n");
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" SHL 1\r\n");
    EMIT_CODE(" OR R0\r\n");
    EMIT_CODE(" LD R5\r\n");
    	
    // ARMAZENAMENTO - Salva entrada A deslocada em pilha local
    EMIT_CODE(" PUSH R2\r\n");
    EMIT_CODE(" STL R5\r\n");
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD 6\r\n"); // 20
    EMIT_CODE(" SBW\r\n");
    EMIT_CODE(" STL R4\r\n");
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD 7\r\n"); // 21
    EMIT_CODE(" SBW\r\n");
    EMIT_CODE(" POP R2\r\n");
    	
    // REDEFINIÇÃO - Desloca bit de isolamento do quociente ou ler parte baixa
    EMIT_CODE(" POP R0\r\n");
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" PUSH R0\r\n");
    EMIT_CODE(" SHR 1\r\n");
    EMIT_CODE(" JZ @+4\r\n");
    EMIT_CODE(" JP @+6\r\n");
    EMIT_CODE(" STL R1\r\n");
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD 0x80\r\n");
    EMIT_CODE(" LD R0\r\n");
    
	// REGULARIZAÇÃO - Empilha isolamento e parte alta do divisor	
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" PUSH R0\r\n");
    EMIT_CODE(" PUSHD\r\n");
    
    // TERMOS DA DIVISÃO - Empilha dividendo/divisor e realiza subtração
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" STL R3\r\n");
    EMIT_CODE(" LD R6\r\n");
    EMIT_CODE(" STL R5\r\n");
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" STL R4\r\n");
    EMIT_CODE(" SUB R3\r\n");
	operate_high_part(R3, NODE_SUB);
    
    // RETORNO - Armazena resultado do resto da divisão (Subtração 16 bits)
	EMIT_CODE(" LD R4\r\n");
    EMIT_CODE(" POP R5\r\n");
    EMIT_CODE(" STL R6\r\n");
    EMIT_CODE(" LD R3\r\n");
    	
    // DESVIO DE FLUXO - Desvia quando Dividendo >= Divisor
    EMIT_CODE(" JC @+14\r\n");
    
    // CONDIÇÃO - Se Dividendo < Divisor, armazena entrada A e define 0 na pilha
	EMIT_CODE(" STD 7\r\n"); // 21
    EMIT_CODE(" SBP\r\n");
    EMIT_CODE(" LD R4\r\n");
    EMIT_CODE(" STD 6\r\n"); // 20
    EMIT_CODE(" SBP\r\n");
    EMIT_CODE(" LD R5\r\n");
    EMIT_CODE(" CDR\r\n");
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" JP @+5\r\n");
    
    // CONDIÇÃO - Se Dividendo >= Divisor, mantém resto e define 1 na pilha
    EMIT_CODE(" STD 1\r\n");
    EMIT_CODE(" PUSHD\r\n");
    	
    // FORMAÇÃO - Desloca e define bit da pilha no quociente
	EMIT_CODE(" STD 9\r\n"); // 23
    EMIT_CODE(" SBP\r\n");
    EMIT_CODE(" SHL 1\r\n");
    EMIT_CODE(" LD R6\r\n");
    EMIT_CODE(" POPD\r\n");
	EMIT_CODE(" OR R6\r\n");
    EMIT_CODE(" PUSH R2\r\n");
    EMIT_CODE(" LD R2\r\n");
	EMIT_CODE(" STD 9\r\n"); // 23
    EMIT_CODE(" SBW\r\n");
    EMIT_CODE(" POP R2\r\n");	
    EMIT_CODE(" JC @+5\r\n");
    EMIT_CODE(" CDR\r\n");
    EMIT_CODE(" JP @+4\r\n");
    EMIT_CODE(" STD 1\r\n");
    EMIT_CODE(" LD R6\r\n");
    EMIT_CODE(" STD 8\r\n"); // 22
    EMIT_CODE(" SBP\r\n");
    EMIT_CODE(" SHL 1\r\n");
    EMIT_CODE(" OR R6\r\n");
    EMIT_CODE(" PUSH R2\r\n");
    EMIT_CODE(" LD R2\r\n");
	EMIT_CODE(" STD 8\r\n"); // 22
    EMIT_CODE(" SBW\r\n");
    EMIT_CODE(" POP R2\r\n");
    	
    // TRANSFERÊNCIA - Empilha resto da divisão ou entrada
    EMIT_CODE(" PUSH R5\r\n");
    EMIT_CODE(" PUSH R4\r\n");
    	
    // CONTAGEM - Decrementa reg. até 16 vezes (16 iterações)
    rx_idc_config(R7);
    EMIT_CODE(" DECR\r\n");
    EMIT_CODE(" JZ @+4\r\n");
    EMIT_CODE(" JP @-150\r\n");
    	
    // FINALIZAÇÃO - Regulariza a pilha
    EMIT_CODE(" STD -6\r\n");
    EMIT_CODE(" SSP\r\n");
	
	EMIT_CODE(" RET\r\n");

    expression_width = old_width;
    func_decl = old_func_decl;
}

void gen_math(AST *node, bool is_assign, int rx, int type){
    
    // -------------------------------------------------
    // ENDEREÇO DE VETOR BYTE GLOBAL + ÍNDICE
    // -------------------------------------------------

    bool byte_array_address_add = false;

    if(type == NODE_ADD &&
       expression_width == WIDTH_WORD &&
       node->left &&
       node->left->type == NODE_ADDRESS &&
       node->left->right &&
       node->left->right->ident){

        int var = find_vars(node->left->right->ident);

        if(var != -1){
            byte_array_address_add =
                scope_var->var[var].scope == GLOBAL &&
                scope_var->var[var].is_array &&
                scope_var->var[var].type == TYPE_BYTE;
        }
    }

    if(byte_array_address_add){

        ExprWidth index_width = infer_eval_width(node->right);

        // Calcula o índice na sua largura natural.
        expression_width = index_width;

        gen(node->right, is_assign, rx);

        // BYTE -> WORD: extensão com zero.
        if(index_width == WIDTH_BYTE)
            gen_zero_extend_word(rx);

        // A partir daqui, a operação é WORD.
        expression_width = WIDTH_WORD;

        EMIT_CODE(" LD R%d\r\n", rx);

        gen(node->left, is_assign, rx + 1);

        EMIT_CODE(" ADD R%d\r\n", rx);

        operate_high_part(rx, NODE_ADD);

        ctx.RX = rx;

        return;
    }
    
    // Multiplicação WORD
    if(type == NODE_MUL && expression_width == WIDTH_WORD){

        bool preserve_r0 = rx > 0;

        if(preserve_r0){
            EMIT_CODE(" PUSH R0\r\n");
        }

        gen(node->right, is_assign, rx);
        EMIT_CODE(" LD R%d\r\n", rx);

        if(rx == 0)
            EMIT_CODE(" PUSHD\r\n");

        gen(node->left, is_assign, rx + 1);

        if(rx == 0){

            // Preserva AL.
            EMIT_CODE(" LD R1\r\n");

            // Recupera AH e BL.
            EMIT_CODE(" POP R2\r\n");
            EMIT_CODE(" POP R3\r\n");

            // Restaura AL e executa AL * BL.
            EMIT_CODE(" STL R1\r\n");
            EMIT_CODE(" MUL R3\r\n");

        }else{

            // Preserva AL.
            EMIT_CODE(" LD R%d\r\n", rx + 1);

            // Executa AL * BL.
            EMIT_CODE(" MUL R%d\r\n", rx);
        }

        operate_mul_word(rx);

        if(preserve_r0){

            EMIT_CODE(" POP R%d\r\n", rx + 3);
            EMIT_CODE(" POP R0\r\n");
            EMIT_CODE(" PUSH R%d\r\n", rx + 3);

        }
		
		ctx.RX = rx;
        return;
    }
	
	// Divisão e módulo WORD
	if((type == NODE_DIV || type == NODE_MOD) && expression_width == WIDTH_WORD){
	
	    bool preserve_regs = rx > 0;
	
	    if(preserve_regs){
	        for(int i = 0; i < rx; i++)
	            EMIT_CODE(" PUSH R%d\r\n", i);
	    }
	
	    gen(node->right, is_assign, rx);
	    EMIT_CODE(" LD R0\r\n");
	    EMIT_CODE(" PUSHD\r\n");
	
	    gen(node->left, is_assign, rx + 1);
	
	    EMIT_CODE(" LD R1\r\n");
	    EMIT_CODE(" POP R2\r\n");
	    EMIT_CODE(" POP R3\r\n");
	    EMIT_CODE(" POP R6\r\n");
	
	    //operate_div_word(type == NODE_MOD);
	    div_word_used = true;

		EMIT_CODE(" CALL _wrx_div\r\n");
		
		// MÓDULO - Recupera o resto em vez do quociente.
		if(type == NODE_MOD){
		    EMIT_CODE(" STL R5\r\n");
		    EMIT_CODE(" LD R2\r\n");
		    EMIT_CODE(" STD 8\r\n"); // 22
		    EMIT_CODE(" SBW\r\n");
		
		    EMIT_CODE(" STL R4\r\n");
		    EMIT_CODE(" LD R2\r\n");
		    EMIT_CODE(" STD 9\r\n"); // 23
		    EMIT_CODE(" SBW\r\n");
		}
	
	    if(preserve_regs){
	        // Restaura os registradores externos.
	        for(int i = rx - 1; i >= 0; i--)
	            EMIT_CODE(" POP R%d\r\n", i);
	    }
	    
	    // Recupera o byte alto na pilha.
	    EMIT_CODE(" STD 8\r\n"); // 22
	    EMIT_CODE(" SBP\r\n");
	    EMIT_CODE(" PUSHD\r\n");
	
	    // Recupera o byte baixo no DR.
	    EMIT_CODE(" STD 9\r\n"); // 23
	    EMIT_CODE(" SBP\r\n");
	    
	    EMIT_CODE(" PUSHD\r\n");
	    EMIT_CODE(" STD %d\r\n", rx + 2);
	    EMIT_CODE(" SSP\r\n");
	    EMIT_CODE(" POPB\r\n");
	    if(rx){
	    	EMIT_CODE(" STD %d\r\n", -rx);
	    	EMIT_CODE(" SSP\r\n");	
		}
	    EMIT_CODE(" POPD\r\n");
		
		ctx.RX = rx;
	    return;
	}

    // Operações existentes: BYTE e demais operações.
    gen(node->right, is_assign, rx);
    EMIT_CODE(" LD R%d\r\n", rx);

    if(type != NODE_NOT_BIT){
        gen(node->left, is_assign, ++rx);
        rx--;
    }

    EMIT_CODE(" %s R%d\r\n", math_operation[type], rx);
    operate_high_part(rx, type);
    ctx.RX = rx;
}


void gen_math_exp(AST *node, bool is_assign, int rx){
	rx++;
    rx_idc_config(rx);
    
	gen(node->right, is_assign, rx);
	EMIT_CODE(" LD R%d\r\n", rx++);
	EMIT_CODE(" DECR\r\n");
	EMIT_CODE(" JC @+6\r\n");
	EMIT_CODE(" STD 1\r\n");
	EMIT_CODE(" JP exp_end_%d\r\n", label_count);
	EMIT_CODE(" DECR\r\n");
    gen(node->left, is_assign, rx);
    EMIT_CODE(" JC @+4\r\n");
    EMIT_CODE(" JP exp_end_%d\r\n", label_count);
    EMIT_CODE(" LD R%d\r\n", rx);
    EMIT_CODE(" %s R%d\r\n", math_operation[NODE_MUL], rx);
    EMIT_CODE(" DECR\r\n");
    EMIT_CODE(" JC @-2\r\n");
    EMIT_CODE("exp_end_%d:\r\n", label_count++);
}

void gen_move(AST *node, int bit, OperandType type, OperandType reg){
	if(type == LITERAL){
		if(node->ident)
			EMIT_CODE(" STD %s::%d\r\n", node->ident, bit);
		else if(!bit){
			if(expression_width == WIDTH_WORD){
				EMIT_CODE(" STD 0x%02X\r\n", (node->value >> 8) & 0xFF);
				EMIT_CODE(" PUSHD\r\n");
				word_attr = true;
				EMIT_CODE(" STD 0x%02X\r\n", node->value & 0xFF);
			}else{
				EMIT_CODE(" STD 0x%02X\r\n", node->value & 0xFF);
			}
		}
		else{
			EMIT_CODE(" STD 0x%03X::%d\r\n", node->value & 0xFFF, bit);	
		}		
	}else{
		EMIT_CODE(" STL R%d\r\n", reg);
	}
}


void gen_shift(AST *node, bool is_assign, int rx, int type){
	//ExprWidth left_width = (expression_width == WIDTH_WORD) ? WIDTH_WORD : infer_eval_width(node->left);
    bool force_this_shift = force_byte_index;
	// O sinalizador vale somente para este deslocamento.
	force_byte_index = false;
		
	ExprWidth left_width = force_this_shift ? WIDTH_BYTE
		                     				: ((expression_width == WIDTH_WORD)
		                         				? WIDTH_WORD
		                         				: infer_eval_width(node->left));
	
	ExprWidth right_width = infer_node_width(node->right);

    int max_shift = (left_width == WIDTH_WORD) ? 15 : 7;

    // O lado direito precisa ser BYTE.
    if(right_width != WIDTH_BYTE){
        set_error(ERR_IMCOMPATIBLE_TYPE);
        return;
    }

    // Quantidade literal: verifica os limites.
    if(node->right->type == NODE_NUM){
        int shift = node->right->value;
        if(shift < 0 || shift > max_shift){
            set_error(ERR_INVALID_SHIFT_COUNT);
            return;
        }
    }
    
    bool is_word = expression_width == WIDTH_WORD;
    bool is_left = type == NODE_SHT_LEFT;
    int shift = 0;
    
	if(node->right->type == NODE_NUM){
		shift = node->right->value;
		int shift_aux = 0;
		int sht_count = 0;
		int shift_vec[3] = {0};
		if(shift == 0)
            return;    
    	//gen(node->left, is_assign, rx);
    	// Preserva a largura final da operação.
		ExprWidth result_width = expression_width;
		
		// Gera o operando na sua largura original.
		expression_width = left_width;
		
		gen(node->left, is_assign, rx);
		
		// Se o resultado WORD será utilizado como BYTE,
		// descarta o byte alto que permaneceu na pilha.
		if(result_width == WIDTH_BYTE && left_width == WIDTH_WORD){
		    EMIT_CODE(" POP R%d\r\n", rx);
		}

		// Se o resultado precisa ser WORD, mas o operando
		// é BYTE, realiza a extensão antes do deslocamento.
		if(result_width == WIDTH_WORD && left_width == WIDTH_BYTE)
		    gen_zero_extend_word(rx);
		
		// Restaura a largura necessária para a operação.
		expression_width = result_width;

    	if(expression_width == WIDTH_WORD){
    		shift_aux = shift;
	    	while(shift_aux > 7){
	    		shift_aux -= 7;
	    		shift_vec[sht_count++] = 7;
			}
			shift_vec[sht_count] = shift_aux;	
		}
    	
		if(expression_width == WIDTH_BYTE){
			EMIT_CODE(" %s %d\r\n", math_operation[type], shift);	
		}else{
	    	for(int i = 0; i <= sht_count; i++){
		    	// Rrx preserva temporariamente o byte baixo.
		    	shift = shift_vec[i];
		        EMIT_CODE(" %s %d\r\n", math_operation[type], shift);
		        EMIT_CODE(" LD R%d\r\n", rx);
		
		        if(type == NODE_SHT_LEFT){
		            // Carry recebido do SHL do byte baixo.
		            if(shift > 1){
			        	EMIT_CODE(" JC @+5\r\n");
			        	EMIT_CODE(" CDR\r\n");
			        	EMIT_CODE(" JP @+3\r\n");
			        	EMIT_CODE(" STL R7\r\n");
			        	EMIT_CODE(" LD R%d\r\n", ++rx);	
					}else{
						EMIT_CODE(" JC @+5\r\n");
			            EMIT_CODE(" CDR\r\n");
			            EMIT_CODE(" JP @+4\r\n");
			            EMIT_CODE(" STD 1\r\n");
			            EMIT_CODE(" LD R%d\r\n", ++rx);	
					}
					EMIT_CODE(" POPD\r\n");	
		            EMIT_CODE(" SHL %d\r\n", shift);
		            EMIT_CODE(" OR R%d\r\n", rx);
					
		            // Devolve o byte alto à pilha.
		            EMIT_CODE(" PUSHD\r\n");
		            EMIT_CODE(" STL R%d\r\n", --rx);
		
		        }else{
		
		            // Primeiro desloca o byte alto.
		            // O Carry resultante será recebido pelo byte baixo.
		            EMIT_CODE(" POPD\r\n");
			        EMIT_CODE(" SHR %d\r\n", shift);
			        EMIT_CODE(" PUSHD\r\n");
		            if(shift > 1){
		            	EMIT_CODE(" JC @+5\r\n");
			        	EMIT_CODE(" CDR\r\n");
			        	EMIT_CODE(" JP @+3\r\n");
			        	EMIT_CODE(" STL R7\r\n");
					}else{
						EMIT_CODE(" JC @+5\r\n");
			            EMIT_CODE(" CDR\r\n");
			            EMIT_CODE(" JP @+4\r\n");
			            EMIT_CODE(" STD 0x80\r\n");	
					}
					EMIT_CODE(" OR R%d\r\n", rx);
		        }
		        shift = shift_aux;
			}
	        
	    }
	}else{
		GenContext previous_context = save_gen_context();
		
		//expression_width = infer_eval_width(node->left);
		expression_width = left_width;
		gen(node->left, is_assign, rx);
		EMIT_CODE(" PUSHD\r\n");
		
		expression_width = infer_eval_width(node->right);		
		gen(node->right, is_assign, rx);
		
		restore_gen_context(previous_context);
		
    	if(left_width == WIDTH_WORD){
    		EMIT_CODE(" JZ @+%d\r\n", ((type == NODE_SHT_LEFT) ? 28 : 26));
	    	EMIT_CODE(" LD R%d\r\n", rx++);
	    	rx_idc_config(rx - 1);
	    	EMIT_CODE(" DECR\r\n");
	    	EMIT_CODE(" POPD\r\n");
	    	EMIT_CODE(" %s 1\r\n", math_operation[type]);
    		EMIT_CODE(" LD R%d\r\n", rx++);
			if(type == NODE_SHT_LEFT){
    			EMIT_CODE(" JC @+5\r\n");
			    EMIT_CODE(" CDR\r\n");
			    EMIT_CODE(" JP @+4\r\n");
			    EMIT_CODE(" STD 0x01\r\n");
			    EMIT_CODE(" LD R%d\r\n", rx);
			    EMIT_CODE(" POPD\r\n");
			    EMIT_CODE(" SHL 1\r\n");
			    EMIT_CODE(" OR R%d\r\n", rx);
			    EMIT_CODE(" PUSHD\r\n");
			    EMIT_CODE(" STL R%d\r\n", --rx);
			}else{
				EMIT_CODE(" POPD\r\n");
    			EMIT_CODE(" SHR 1\r\n");
    			EMIT_CODE(" PUSHD\r\n");
				EMIT_CODE(" JC @+5\r\n");
			    EMIT_CODE(" CDR\r\n");
			    EMIT_CODE(" JP @+4\r\n");
			    EMIT_CODE(" STD 0x80\r\n");
				EMIT_CODE(" OR R%d\r\n", --rx);
			}
			EMIT_CODE(" DECR\r\n");
	    	if(type == NODE_SHT_LEFT)
	    		EMIT_CODE(" JC @-16\r\n");
	    	else
	    		EMIT_CODE(" JC @-14\r\n");
		}else{
			EMIT_CODE(" JZ @+14\r\n");
	    	EMIT_CODE(" LD R%d\r\n", rx++);
	    	rx_idc_config(rx - 1);
	    	EMIT_CODE(" DECR\r\n");
	    	EMIT_CODE(" POPD\r\n");
	    	EMIT_CODE(" %s 1\r\n", math_operation[type]);
			EMIT_CODE(" DECR\r\n");
			EMIT_CODE(" JC @-2\r\n");
		}
		
		EMIT_CODE(" JP @+3\r\n");
    	EMIT_CODE(" POPD\r\n");
    	--rx;
	}
}

/*
void gen_shift(AST *node, bool is_assign, int rx, int type){
	
	ExprWidth left_width = infer_eval_width(node->left);
    ExprWidth right_width = infer_node_width(node->right);

    int max_shift = (left_width == WIDTH_WORD) ? 15 : 7;

    // O lado direito precisa ser BYTE.
    if(right_width != WIDTH_BYTE){
        set_error(ERR_IMCOMPATIBLE_TYPE);
        return;
    }

    // Quantidade literal: verifica os limites.
    if(node->right->type == NODE_NUM){
        int shift = node->right->value;
        if(shift < 0 || shift > max_shift){
            set_error(ERR_INVALID_SHIFT_COUNT);
            return;
        }
    }
    
    bool is_word = expression_width == WIDTH_WORD;
    bool is_left = type == NODE_SHT_LEFT;
    int shift = 0;

    // -------------------------------------------------
    // DESLOCAMENTO COM VALOR LITERAL
    // -------------------------------------------------
    if(node->right->type == NODE_NUM){
        shift = node->right->value;
        gen(node->left, is_assign, rx);

        if(shift == 0)
            return;

        if(!is_word){
            // BYTE: SHL/SHR aceitam literais de 0 a 7.
            EMIT_CODE(" %s %d\r\n", math_operation[type], shift);
            return;
        }

        // WORD: inicia sem Carry de entrada.
        EMIT_CODE(" DC\r\n");

        if(is_left){

            // Primeiro desloca o byte baixo.
            EMIT_CODE(" SHL 1\r\n");

            // Depois propaga o Carry para o byte alto.
            operate_high_part(rx, type);

        }else{

            // Desloca o alto e depois o baixo.
            operate_high_part(rx, type);
        }

        return;
    }

    // -------------------------------------------------
    // DESLOCAMENTO COM QUANTIDADE VARIÁVEL
    // -------------------------------------------------

    rx_idc_config(rx);

    gen(node->left, is_assign, rx);

    // Preserva o byte baixo (e o alto, se WORD).
    EMIT_CODE(" PUSHD\r\n");

    gen(node->right, is_assign, rx);

    // BYTE ou WORD: zero significa nenhum deslocamento.
    if(!is_word){

        EMIT_CODE(" JZ @+9\r\n");
        EMIT_CODE(" LD R%d\r\n", rx);
        EMIT_CODE(" DECR\r\n");
        EMIT_CODE(" POPD\r\n");
        EMIT_CODE(" %s 1\r\n", math_operation[type]);
        EMIT_CODE(" DECR\r\n");
        EMIT_CODE(" JC @-2\r\n");
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" POPD\r\n");

        return;
    }

    // -------------------------------------------------
    // WORD: DESLOCAMENTO BIT A BIT
    // -------------------------------------------------

    // Salta o laço se a quantidade for zero.
    EMIT_CODE(" JZ @+16\r\n");

    // Preserva a quantidade de deslocamentos.
    EMIT_CODE(" LD R%d\r\n", rx);
    EMIT_CODE(" DECR\r\n");

    // Recupera o byte baixo.
    EMIT_CODE(" POPD\r\n");

    // Primeira operação não deve receber Carry anterior.
    EMIT_CODE(" CDR\r\n");

    if(is_left){

        // Baixo primeiro.
        EMIT_CODE(" SHL 1\r\n");

        // Alto recebe o Carry do baixo.
        operate_high_part(rx + 1, type);

    }else{

        // Alto primeiro, depois baixo.
        operate_high_part(rx + 1, type);
    }

    // Continua enquanto houver deslocamentos.
    EMIT_CODE(" DECR\r\n");
    EMIT_CODE(" JC @-9\r\n");

    // Restaura a organização da pilha.
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" POPD\r\n");
}
*/

void gen_word_state(int type){
	bool is_math_condition =	type == NODE_AND_BIT ||	type == NODE_OR_BIT  ||
				    			type == NODE_XOR_BIT || type == NODE_NOT_BIT ||
				    			type == NODE_AND || type == NODE_OR ||
								type == NODE_ADD || type == NODE_SUB ||
								type == NODE_MUL || type == NODE_DIV ||
								type == NODE_MOD || type == NODE_IDENT ||
								type == NODE_POINTER;
				    
	if(expression_width == WIDTH_WORD && is_math_condition){
		EMIT_CODE(" POP R%d\r\n", ctx.RX + 1);
		EMIT_CODE(" OR R%d\r\n", ctx.RX + 1);
	}
}

/*
void gen_logic(AST *node, bool is_assign, int rx, int type){
	gen(node->right, is_assign, rx);
	if(type != NODE_NOT){
		if(expression_width == WIDTH_WORD)
			gen_word_state(node->type);
		EMIT_CODE(" JZ @+4\r\n");
    	EMIT_CODE(" %s\r\n", cond_state[TRUE_INDEX]);
    	EMIT_CODE(" LD R%d\r\n", rx++);
    	gen(node->left, is_assign, rx);
    	if(expression_width == WIDTH_WORD)
			gen_word_state(node->type);
    	EMIT_CODE(" JZ @+4\r\n");
    	EMIT_CODE(" %s\r\n", cond_state[TRUE_INDEX]);
    	EMIT_CODE(" %s R%d\r\n", math_operation[type], --rx);	
	}else{
		if(node->right->type != NODE_AND && node->right->type != NODE_OR)
			gen_word_state(node->right->type);
		
		EMIT_CODE(" JZ @+5\r\n");
		EMIT_CODE(" %s\r\n", cond_state[FALSE_INDEX]);
		EMIT_CODE(" JP @+4\r\n");
		EMIT_CODE(" %s\r\n", cond_state[TRUE_INDEX]);
		EMIT_CODE(" LD R%d\r\n", rx);
	}
	ctx.RX = rx;
}
*/


void gen_logic(AST *node, bool is_assign, int rx, int type){

    //ExprWidth previous_width = expression_width;
    GenContext previous_context = save_gen_context();

    if(type != NODE_NOT){

        // -------------------------------------------------
        // Lado direito
        // -------------------------------------------------

        expression_width = infer_eval_width(node->right);

        gen(node->right, is_assign, rx);

        // Somente valores WORD precisam da regularização.
        if(infer_node_width(node->right) == WIDTH_WORD){
            expression_width = WIDTH_WORD;
            gen_word_state(node->right->type);
        }

        EMIT_CODE(" JZ @+4\r\n");
        EMIT_CODE(" %s\r\n", cond_state[TRUE_INDEX]);

        EMIT_CODE(" LD R%d\r\n", rx++);

        // -------------------------------------------------
        // Lado esquerdo
        // -------------------------------------------------

        expression_width = infer_eval_width(node->left);

        gen(node->left, is_assign, rx);

        if(infer_node_width(node->left) == WIDTH_WORD){
            expression_width = WIDTH_WORD;
            gen_word_state(node->left->type);
        }

        EMIT_CODE(" JZ @+4\r\n");
        EMIT_CODE(" %s\r\n", cond_state[TRUE_INDEX]);

        EMIT_CODE(" %s R%d\r\n", math_operation[type], --rx);

    }else{

        expression_width = infer_eval_width(node->right);

        gen(node->right, is_assign, rx);

        if(infer_node_width(node->right) == WIDTH_WORD)
            gen_word_state(node->right->type);

        EMIT_CODE(" JZ @+5\r\n");
        EMIT_CODE(" %s\r\n", cond_state[FALSE_INDEX]);
        EMIT_CODE(" JP @+4\r\n");
        EMIT_CODE(" %s\r\n", cond_state[TRUE_INDEX]);

        EMIT_CODE(" LD R%d\r\n", rx);
    }

	/*
    expression_width = previous_width;
    ctx.RX = rx;
    */
    // Uma expressão lógica produz resultado BYTE.
	restore_gen_context(previous_context);
	
	word_attr = false;
	word_decl = false;
	
	ctx.RX = rx;
}


void gen_addr(AST *node){
	gen_move(node, HIGH_PART, LITERAL, 0);
	EMIT_CODE(" OUT P0\r\n");
    gen_move(node, LOW_PART, LITERAL, 0);
    EMIT_CODE(" OUT P1\r\n");
}

// Aloca um byte local
void alloc_local_byte(){
	EMIT_CODE(" STD 1\r\n");
	EMIT_CODE(" SSP\r\n");
}

// Aloca uma word local
void alloc_local_word(){
	EMIT_CODE(" STD 2\r\n");
	EMIT_CODE(" SSP\r\n");
}

// Ler endereço nomeado
void read_address_ident(AST *node){
	EMIT_CODE(" STD %s::8\r\n", node->ident);
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STD %s::0\r\n", node->ident);
}

// Endereço Nomeado
void write_address_ident(AST *node){
	EMIT_CODE(" STD %s::8\r\n", node->ident);
	EMIT_CODE(" OUT P0\r\n");
	EMIT_CODE(" STD %s::0\r\n", node->ident);
	EMIT_CODE(" OUT P1\r\n");
}

// Endereço Numérico
void write_address_number(AST *node){
	EMIT_CODE(" STD 0x%03X::8\r\n", node->value);
	EMIT_CODE(" OUT P0\r\n");
	EMIT_CODE(" STD 0x%03X::0\r\n", node->value);
	EMIT_CODE(" OUT P1\r\n");
}

// Escreve endereço
void read_address(){
    EMIT_CODE(" IN P0\r\n");
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" IN P1\r\n");
    EMIT_CODE(" PUSHD\r\n");	
}

// Escreve endereço
void write_address(){
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" OUT P1\r\n");
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" OUT P0\r\n");	
}

// Escreve endereço Sem 1ª POP
void write_address_opt(){
    EMIT_CODE(" OUT P1\r\n");
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" OUT P0\r\n");	
}

// Ler byte global
void read_global_byte(){
	EMIT_CODE(" IN P2\r\n");
}

// Ler word global
void read_global_word(){
	EMIT_CODE(" STD 0x01\r\n");
	EMIT_CODE(" IDC\r\n");
	EMIT_CODE(" INCR\r\n");
	EMIT_CODE(" IN P2\r\n");
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" DECR\r\n");
	EMIT_CODE(" IN P2\r\n");
}

// Escreve byte global
void write_global_byte(){
	EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" OUT P2\r\n");	
}

// Escreve word global
void write_global_word(){
	EMIT_CODE(" STD 0x01\r\n");
	EMIT_CODE(" IDC\r\n");
	EMIT_CODE(" POPD\r\n");
	EMIT_CODE(" OUT P2\r\n");
	EMIT_CODE(" INCR\r\n");
	EMIT_CODE(" POPD\r\n");
	EMIT_CODE(" OUT P2\r\n");
}

// Ler byte local
void read_local_byte(int offset){
    EMIT_CODE(" STD %d\r\n", offset);
    EMIT_CODE(" SBP\r\n");
}

// Ler word local
void read_local_word(int offset){
    EMIT_CODE(" STD %d\r\n", offset - 1);
    EMIT_CODE(" SBP\r\n");
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" STD %d\r\n", offset);
    EMIT_CODE(" SBP\r\n");
}

// Escreve byte local
void write_local_byte(int offset){
	EMIT_CODE(" LD R2\r\n");
	EMIT_CODE(" STD %d\r\n", offset);
	EMIT_CODE(" SBW\r\n");
}

// Escreve word local
void write_local_word(int offset){
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD %d\r\n", offset);
    EMIT_CODE(" SBW\r\n");
    
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD %d\r\n", offset - 1);
    EMIT_CODE(" SBW\r\n");	
}


// Ler parâmetro byte
void read_param_byte(int offset){
	EMIT_CODE(" STD %d\r\n", offset);
	EMIT_CODE(" ABP\r\n");
}

// Ler parâmetro word
void read_param_word(int offset){
	EMIT_CODE(" STD %d\r\n", offset + 1);
	EMIT_CODE(" ABP\r\n");
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STD %d\r\n", offset);
	EMIT_CODE(" ABP\r\n");
}

// Escreve parâmetro byte
void write_param_byte(int offset){
	EMIT_CODE(" LD R2\r\n");
	EMIT_CODE(" STD %d\r\n", offset);
	EMIT_CODE(" SBW\r\n");
}

// Escreve parâmetro word
void write_param_word(int offset){
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD %d\r\n", offset);
    EMIT_CODE(" SBW\r\n");
    
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" LD R2\r\n");
    EMIT_CODE(" STD %d\r\n", offset - 1);
    EMIT_CODE(" SBW\r\n");	
}

// Escreve BYTE usando offset dinâmico em um registrador.
// R2 já deve conter o valor a ser escrito.
void write_param_byte_dynamic(int offset_rx){

    EMIT_CODE(" STL R%d\r\n", offset_rx);
    EMIT_CODE(" SBW\r\n");
}

// Escreve WORD usando offset dinâmico.
// R2 contém o byte baixo e high_rx contém o byte alto.
void write_param_word_dynamic(int offset_rx, int high_rx){

	EMIT_CODE(" STD 0x80\r\n");
	EMIT_CODE(" IDC\r\n");
    // Escreve o byte baixo.
    EMIT_CODE(" STL R%d\r\n", offset_rx);
    EMIT_CODE(" INCR\r\n");
    EMIT_CODE(" SBW\r\n");

    // Prepara e escreve o byte alto.
    EMIT_CODE(" STL R%d\r\n", high_rx);
    EMIT_CODE(" LD R2\r\n");

    EMIT_CODE(" STL R%d\r\n", offset_rx);
	EMIT_CODE(" SBW\r\n");
}

// Salva o BP atual e ativa o frame do chamador.
void enter_caller_frame(){

    EMIT_CODE(" PUSHB\r\n");

    EMIT_CODE(" STD 1\r\n");
    EMIT_CODE(" ABP\r\n");
    EMIT_CODE(" PUSHD\r\n");

    EMIT_CODE(" CDR\r\n");
    EMIT_CODE(" ABP\r\n");
    EMIT_CODE(" PUSHD\r\n");

    EMIT_CODE(" POPB\r\n");
}

// Restaura o BP da função atual.
void leave_caller_frame(){

    EMIT_CODE(" POPB\r\n");
}

int write_local_caller_pointer(int offset_rx, bool isWord, int high_rx){
    // Ativa temporariamente o frame do chamador.
    enter_caller_frame();

    // Escreve usando o offset positivo do chamador.
    if(isWord)
        write_param_word_dynamic(offset_rx, high_rx);
    else
        write_param_byte_dynamic(offset_rx);

    // Restaura o frame da função atual.
    leave_caller_frame();

    return 1;	
}

int write_local_param_pointer(int param_offset, bool isWord, int rx){

    // Seleciona registradores temporários.
    // R2 é reservado para o valor utilizado por SBW.
    int offset_rx = rx + 1;
    if(offset_rx == 2)	offset_rx++;
    int high_rx = offset_rx + 1;
    if(high_rx == 2)	high_rx++;

    if(offset_rx > 7 || (isWord && high_rx > 7)){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    // Preserva o valor da expressão.
    // BYTE: DR -> R2.
    // WORD: DR -> R2 (baixo), pilha -> high_rx (alto).
    EMIT_CODE(" LD R2\r\n");

    if(isWord)
        EMIT_CODE(" POP R%d\r\n", high_rx);

    // Recupera o endereço armazenado no parâmetro local.
    EMIT_CODE(" STD %d\r\n", param_offset);
    EMIT_CODE(" ABP\r\n");
    EMIT_CODE(" LD R%d\r\n", offset_rx);
    
	return write_local_caller_pointer(offset_rx, isWord, high_rx);
}

// Escreve byte local na atribuição
void write_local_byte_assign(){
	EMIT_CODE(" POP R0\r\n");
	EMIT_CODE(" POP R2\r\n");
	EMIT_CODE(" STL R0\r\n");
	EMIT_CODE(" SBW\r\n");
}

// Escreve word local na atribuição
void write_local_word_assign(){
	EMIT_CODE(" STD 0x80\r\n");
	EMIT_CODE(" IDC\r\n");
	EMIT_CODE(" POP R0\r\n");
	EMIT_CODE(" POP R2\r\n");
	EMIT_CODE(" STL R0\r\n");
	EMIT_CODE(" SBW\r\n");
	
	EMIT_CODE(" POP R2\r\n");
	EMIT_CODE(" DECR\r\n");
	EMIT_CODE(" SBW\r\n");
}

// Escreve parâmetro byte
void write_param_byte_assign(){
	EMIT_CODE(" STD 0x80\r\n");
	EMIT_CODE(" IDC\r\n");
	EMIT_CODE(" POP R0\r\n");
	EMIT_CODE(" POP R2\r\n");
	EMIT_CODE(" NOT R0\r\n");
	EMIT_CODE(" INCR\r\n");
	EMIT_CODE(" SBW\r\n");
}

// Escreve parâmetro word na atribuição
void write_param_word_assign(){
	EMIT_CODE(" STD 0x80\r\n");
	EMIT_CODE(" IDC\r\n");
	EMIT_CODE(" POP R0\r\n");
	EMIT_CODE(" POP R2\r\n");
	EMIT_CODE(" NOT R0\r\n");
	EMIT_CODE(" INCR\r\n");
	EMIT_CODE(" SBW\r\n");
	
	EMIT_CODE(" POP R2\r\n");
	EMIT_CODE(" DECR\r\n");
	EMIT_CODE(" SBW\r\n");
}


void read_local_address(int offset){
	EMIT_CODE(" STD %d\r\n", offset);
}

void read_local_pointer_byte(){
	EMIT_CODE(" SBP\r\n");
}

void read_local_auto_address(int offset){

    // Bit 15 = 1: identifica endereço local.
    EMIT_CODE(" STD 0x80\r\n");
    EMIT_CODE(" PUSHD\r\n");

    // Byte baixo: offset da variável local.
    read_local_address(offset);
}

void read_local_pointer_word(int rx){
    EMIT_CODE(" LD R%d\r\n", ++rx);
    EMIT_CODE(" SBP\r\n");
    EMIT_CODE(" PUSHD\r\n");
	
	rx_idc_config(rx);
	
    EMIT_CODE(" INCR\r\n");
    EMIT_CODE(" STL R%d\r\n", rx--);
    EMIT_CODE(" SBP\r\n");
}

// -------------------------------------------------
// Leitura através de ponteiros
// -------------------------------------------------

void read_global_pointer(bool isWord){

    write_address_opt();

    if(isWord)
        read_global_word();
    else
        read_global_byte();
}


void read_local_pointer(bool isWord, int rx){

    if(isWord)
        read_local_pointer_word(rx);
    else
        read_local_pointer_byte();
}


// -------------------------------------------------
// Escrita através de ponteiros
// -------------------------------------------------

void write_global_pointer(bool isWord){

    write_address();

    if(isWord)
        write_global_word();
    else
        write_global_byte();
}


void write_local_pointer(bool isWord){

    if(isWord)
        write_local_word_assign();
    else
        write_local_byte_assign();
}


// Lê BYTE ou WORD de uma variável LOCAL
// pertencente ao frame do chamador.
//
// Pré-condição:
//   offset_rx contém o offset da variável no frame externo.
//
// Resultado:
//   BYTE: resultado em DR.
//   WORD: byte alto na pilha e byte baixo em DR.
//
// O BP original é restaurado ao final.
void read_local_caller_pointer(int offset_rx, bool isWord, int rx){

    // Ativa temporariamente o frame do chamador.
    enter_caller_frame();

    // Recupera o offset da variável externa.
    EMIT_CODE(" STL R%d\r\n", offset_rx);

    if(isWord){

        // Lê WORD: byte alto na pilha e baixo em DR.
        read_local_pointer_word(rx);

        // Preserva o resultado enquanto restaura BP.
        EMIT_CODE(" LD R%d\r\n", rx + 2);
        EMIT_CODE(" POP R%d\r\n", rx + 3);

        leave_caller_frame();

        EMIT_CODE(" STL R%d\r\n", rx + 2);

        // Recoloca o byte alto na pilha.
        EMIT_CODE(" PUSH R%d\r\n", rx + 3);

    }else{

        // Lê BYTE.
        read_local_pointer_byte();

        // Preserva o resultado enquanto restaura BP.
        EMIT_CODE(" LD R%d\r\n", rx + 2);

        leave_caller_frame();

        EMIT_CODE(" STL R%d\r\n", rx + 2);
    }
}


void read_param_pointer_byte(){
	EMIT_CODE(" ABP\r\n");
}

void read_param_pointer_word(int rx){

    // Preserva o endereço-base.
    EMIT_CODE(" LD R%d\r\n", ++rx);

    // Calcula endereço-base + 1.
    EMIT_CODE(" STD 1\r\n");
    EMIT_CODE(" ADD R%d\r\n", rx);

    // Lê o byte alto.
    EMIT_CODE(" ABP\r\n");
    EMIT_CODE(" PUSHD\r\n");

    // Recupera o endereço-base.
    EMIT_CODE(" STL R%d\r\n", rx);

    // Lê o byte baixo.
    EMIT_CODE(" ABP\r\n");
}


void save_lresult(){
	EMIT_CODE(" PUSHD\r\n");
}

static AST *find_pointer_base_ident(AST *expr){

    if(!expr)
        return NULL;
	
	if(expr->type == NODE_NUM)
        return NULL;
        
    if(expr->type == NODE_IDENT)
        return expr;

    // Ponteiro e endereço utilizam o operando direito.
    if(expr->type == NODE_POINTER || expr->type == NODE_ADDRESS)
        return find_pointer_base_ident(expr->right);

    // Incremento e decremento utilizam o operando esquerdo.
    if(expr->type == NODE_INC || expr->type == NODE_DEC)
        return find_pointer_base_ident(expr->left);

    // Operadores binários: procura primeiro na esquerda.
    AST *result = find_pointer_base_ident(expr->left);

    if(result)
        return result;

    return find_pointer_base_ident(expr->right);
}

int gen_io_write(AST *node, bool is_assign, int rx){
    bool isGlobal = false;
    bool isWord = false;
    bool isParam = false;
    bool isLocalAddr = false; // PROVISORY
    is_param = false;
    int offset = 0;
    int pointer_var = -1;
	bool isLocalParam = false;
	bool isAutoParam = false;
		
	word_decl = false;
	word_attr = false;
	
	bool target_word = false;
	bool target_width_known = false;
	
	// Variável escalar.
	if(node->left->type == NODE_IDENT && node->left->ident){
	
	    int target_var = find_vars(node->left->ident);
	
	    if(target_var != -1){
	    	target_word = scope_var->var[target_var].type == TYPE_WORD;
			target_width_known = true;
		}
	}
	
	// Elemento de vetor ou acesso por ponteiro.
	else if(node->left->type == NODE_POINTER){
		
		/*
	    int pointee_type = 0;
	
	    if(node->left->right &&
	       node->left->right->type == NODE_IDENT){
	
	        pointee_type = get_param_pointee_type(
	            node->left->right->ident
	        );
	    }
	    */
	    int pointee_type = 0;

		AST *base_ident = find_pointer_base_ident(node->left->right);
		
		if(base_ident && base_ident->ident)
		    pointee_type = get_param_pointee_type(base_ident->ident);
	
	    if(pointee_type == TYPE_WORD){
	    	target_word = true;
	    	target_width_known = true;
		}
	    else if(pointee_type == TYPE_BYTE){
	    	target_word = false;
	    	target_width_known = true;
		}
	    else if(node->left->value == TYPE_WORD){
	    	target_word = true;
	    	target_width_known = true;
		}
	    else if(node->left->value == TYPE_BYTE){
	    	target_word = false;	
	    	target_width_known = true;
		}
	}

	ExprWidth previous_expression_width = expression_width;
	int previous_pointer_read_width = pointer_read_width;

	// Define primeiro o contexto de leitura do ponteiro.
	pointer_read_width = target_word ? 2 : 1;
	
	// Calcula a largura inicial da expressão.
	ExprWidth rhs_width = infer_eval_width(node->right);

	// Propaga a largura do destino para os ponteiros
	// existentes dentro da expressão.
	/*
	infer_pointer_reads(
	    node->right,
	    target_word ? WIDTH_WORD : rhs_width
	);
	*/
	infer_pointer_reads(
	    node->right,
	    target_width_known
	        ? (target_word ? WIDTH_WORD : WIDTH_BYTE)
	        : rhs_width
	);
	
	// Recalcula depois da inferência dos ponteiros.
	rhs_width = infer_eval_width(node->right);
	
	// Deslocamentos destinados a WORD precisam ser
	// avaliados em WORD, mesmo que o primeiro operando
	// seja BYTE.
	bool is_word_shift = (target_word &&
	   (node->right->type == NODE_SHT_LEFT ||
	    node->right->type == NODE_SHT_RIGHT));
	    
	if(is_word_shift)
		rhs_width = WIDTH_WORD;
	
	expression_width = rhs_width;
	
	ctx.RX = rx;
	
	if(node->left->value > 0xFFF){
		optimizer(node->right, false);	
		EMIT_CODE(" OUT P%d\r\n", (node->left->value & 0x7));
	}else{
		int var = -1;
		is_assign = node->left->ident != NULL || node->left->type == NODE_POINTER;
        if(is_assign && node->left->type != NODE_POINTER){
             var = find_vars(node->left->ident);
             if(var == -1){
                if(error_code == ERR_NONE){
        			error_code = ERR_UNEXPECTED_TOKEN;
        			error_line = peek()->line;
        		}
        		printf("Error: Undeclared variable '%s'!\n", node->left->ident);
        		return 0;          
            }        
        }else{
           	AST *expr = node->left;
           	while(expr->type != NODE_IDENT && expr->type != NODE_NUM){
           		if(expr->type == NODE_POINTER || expr->type == NODE_ADDRESS){
           			isLocalAddr = expr->type == NODE_ADDRESS || isLocalAddr; // PROVISORY
					expr = expr->right;
					continue;	
				}
           		expr = expr->left;
			}
			if(expr->type == NODE_NUM){
           		isGlobal = true;
			}else{
           		int idx = find_vars(expr->ident);
           		if(idx == -1){
	                if(error_code == ERR_NONE){
	        			error_code = ERR_UNEXPECTED_TOKEN;
	        			error_line = peek()->line;
	        		}
	        		printf("Error: Undeclared variable '%s'!\n", expr->ident);
	        		return 0;          
            	}
            	isGlobal = scope_var->var[idx].scope == GLOBAL;
	            isParam = scope_var->var[idx].scope == PARAM;
	            isWord = scope_var->var[idx].type == TYPE_WORD;
    			
				pointer_var = idx;
				isLocalParam =	scope_var->var[idx].scope == PARAM &&
				    			scope_var->var[idx].param_mode == PARAM_SCOPE_LOCAL;
				
				isAutoParam = 	scope_var->var[idx].scope == PARAM &&
              					scope_var->var[idx].param_mode == PARAM_SCOPE_AUTO;
				
				//if(isLocalParam && node->left->type == NODE_POINTER)
				//    target_word = rhs_width == WIDTH_WORD;
    
	            word_decl = isWord;
	            offset = (isParam) ? -scope_var->var[idx].addr : scope_var->var[idx].addr;
	            if(is_param){
		        	scope_var->var[idx].scopeval = PARAM;
					is_param = false;	
				}
			}
	        
			optimizer(node->right, false);
			
			// Se o destino for WORD e o resultado for BYTE,
			// realiza a extensão antes de preservar o resultado.
			if(target_word && !is_word_shift &&
			   infer_node_width(node->right) == WIDTH_BYTE){ // rhs_width == WIDTH_BYTE
			    gen_zero_extend_word(ctx.RX);
			}
			
			// Escrita através de parâmetro LOCAL.
			if(isLocalParam && !isLocalAddr &&
			   node->left->type == NODE_POINTER &&
			   node->left->right &&
			   node->left->right->type == NODE_IDENT){
			
			    int ok = write_local_param_pointer(scope_var->var[pointer_var].addr, target_word, rx);
			
			    pointer_read_width = previous_pointer_read_width;
			    expression_width = previous_expression_width;
			
			    return ok;
			}

			save_lresult();
			
			if(node->left->type == NODE_NUM)
			    expression_width = WIDTH_WORD;
			
			gen(node->left, true, rx);
			
			if(isAutoParam){
			    pointer_read_width = previous_pointer_read_width;
			    expression_width = previous_expression_width;
			    return 1;
			}
        }
        
        if(var != -1){
        	// Se for identificador de variável
            isGlobal = scope_var->var[var].scope == GLOBAL;
            isParam = scope_var->var[var].scope == PARAM;
            isWord = scope_var->var[var].type == TYPE_WORD;
            /*
            printf("VAR = '%s'\nPARAM = %d\nTYPE = %d\n", 
										scope_var->var[var].name,
										scope_var->var[var].scope == PARAM,
										scope_var->var[var].type == TYPE_WORD);*/
            word_decl = isWord;
            offset = (isParam) ? -scope_var->var[var].addr : scope_var->var[var].addr;
            
            if(is_assign){
            	optimizer(node->right, false);
            	if(target_word && !is_word_shift &&
				   infer_node_width(node->right) == WIDTH_BYTE){ // rhs_width == WIDTH_BYTE
				
				    gen_zero_extend_word(ctx.RX);
				}
				if(is_param){
		        	scope_var->var[var].scopeval = PARAM;
					is_param = false;	
				}
			}
            
            if(isGlobal){
	            save_lresult();
	            // Identificador Global
	            (is_assign)  ? write_address_ident(node->left)
	                         : write_address();
	                             
	            // && word_attr removido da condição
	        	(isWord)		? write_global_word()
	                            : write_global_byte();
                             				
            }else if(isParam){
            		// && word_attr removido da condição
                  // Identificador de Parâmetro de Função
                 (isWord)		? write_param_word(offset)
                             				: write_param_byte(offset);
            }else{
            	// && word_attr removido da condição
                 // Identificador de Variável Local Interna
                 (isWord)		? write_local_word(offset + 1) // +1 for PUSH
                             				: write_local_byte(offset + 1);      
            }    
        }else{
        	// Se não for identificador (Pode ser expressão, número, etc)
        	bool is_pointer = node->left->type == NODE_POINTER;
        	bool writeWord = isWord && (word_attr || target_word);
			save_lresult();
			
			if(isGlobal || (is_pointer && (!isLocalAddr || isParam))){ // PROVISORY
            	write_global_pointer(writeWord);
            }else if(isParam)
				(isWord && (word_attr || target_word))		? write_param_word_assign()
							 				: write_param_byte_assign();
			else{
            	write_local_pointer(writeWord);
            }
        }
	}
	
	pointer_read_width = previous_pointer_read_width;
	expression_width = previous_expression_width;
	return 1;
}

int gen_io_read(AST *node, bool is_assign){
    int var = -1;
    if(node->ident){
         var = find_vars(node->ident);
         if(var == -1){
            if(error_code == ERR_NONE){
    			error_code = ERR_UNEXPECTED_TOKEN;
    			error_line = peek()->line;
    		}
    		printf("Error: Undeclared variable '%s'!\n", node->ident);
    		return 0;          
        }           
    }
    
    bool isGlobal = false;
    bool isWord = false;
    bool isParam = false;
    bool isAddrNum = var == -1;
    int offset = 0;
  
    if(!isAddrNum){
        isGlobal = scope_var->var[var].scope == GLOBAL;
        isParam = scope_var->var[var].scope == PARAM;
        isWord = scope_var->var[var].type == TYPE_WORD;
        word_attr = isWord || word_attr;
        offset = scope_var->var[var].addr;
        
        // CHANGE
        bool readWord = isWord && (
		    expression_width == WIDTH_WORD || word_decl
		);

        if(isGlobal){
             // Identificador Global
             //if(is_assign)
             //	read_address_ident(node);
             //else{
             	write_address_ident(node);
	        	(readWord)		? read_global_word()	// isWord && word_decl // CHANGE
	                        	: read_global_byte();
			 //}
			  
        }else if(isParam){
              // Identificador de Parâmetro de Função
        	if(is_assign)
            	read_local_address(offset); // +1
            else{
            	(readWord)		? read_param_word(offset)	// isWord && word_decl // CHANGE
                         		: read_param_byte(offset);	
			}    
        }else{
             // Identificador de Variável Local Interna
        	if(is_assign)
            	read_local_address(offset); // +1
            else{
            	(readWord)		? read_local_word(offset + 1) // isWord && word_decl // CHANGE
                         		: read_local_byte(offset + 1); 	
			}      
        }
    }else{
        // Endereço Numérico - Usado em Atribuições
        write_address_number(node);
    }
    
	return 1;
}

int gen_auto_dispatch_begin(int high_rx, int mask_rx, AutoDispatchLabels *labels){
    if(!labels || high_rx < 0 || high_rx > 7 ||
       mask_rx < 0 || mask_rx > 7 || high_rx == mask_rx){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    labels->global_label = label_count++;
    labels->end_label = label_count++;

    // Prepara a máscara 0x80.
    EMIT_CODE(" STD 0x80\r\n");
    EMIT_CODE(" LD R%d\r\n", mask_rx);

    // Recupera o byte alto do endereço.
    EMIT_CODE(" STL R%d\r\n", high_rx);

    // Testa o bit 7.
    EMIT_CODE(" AND R%d\r\n", mask_rx);

    // Bit 7 = 0: GLOBAL.
    // Bit 7 = 1: LOCAL.
    EMIT_CODE(" JZ auto_global_%d\r\n", labels->global_label);

    return 1;
}

void gen_auto_dispatch_local_end(AutoDispatchLabels labels){
    // LOCAL já foi executado.
    // Pula o caminho GLOBAL.
    EMIT_CODE(" JP auto_end_%d\r\n", labels.end_label);
    EMIT_CODE("auto_global_%d:\r\n", labels.global_label);
}


void gen_auto_dispatch_end(AutoDispatchLabels labels){
    EMIT_CODE("auto_end_%d:\r\n", labels.end_label);
}


int gen_auto_dispatch_begin_stack(int low_rx, int high_rx, int mask_rx, AutoDispatchLabels *labels){
    
	if(!labels || low_rx < 0 || low_rx > 7 || high_rx < 0 || high_rx > 7 ||
       mask_rx < 0 || mask_rx > 7 || low_rx == high_rx || low_rx == mask_rx ||
       high_rx == mask_rx){
       	
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    labels->global_label = label_count++;
    labels->end_label = label_count++;

    // Preserva o byte baixo do endereço.
    EMIT_CODE(" LD R%d\r\n", low_rx);

    // Recupera o byte alto da pilha.
    EMIT_CODE(" POPD\r\n");
    EMIT_CODE(" LD R%d\r\n", high_rx);

    // Prepara a máscara 0x80.
    EMIT_CODE(" STD 0x80\r\n");
    EMIT_CODE(" LD R%d\r\n", mask_rx);

    // Testa o bit 7 do byte alto.
    EMIT_CODE(" STL R%d\r\n", high_rx);
    EMIT_CODE(" AND R%d\r\n", mask_rx);

    // Bit 7 = 0: GLOBAL.
    // Bit 7 = 1: LOCAL.
    EMIT_CODE(" JZ auto_global_%d\r\n", labels->global_label);

    return 1;
}


int gen_io_pointer(AST *node, bool is_assign, int rx){
     bool isGlobal = false;
     bool isWord = false;
     bool isParam = false;
     bool isLocalAddr = false;
     bool isLocalParam = false;
     bool word_prev = false;
     bool isAutoParam = false;
     int offset = 0;
     int var = -1;
     bool previous_word_decl = word_decl;
	 bool previous_word_attr = word_attr;
	 int previous_pointer_read_width = pointer_read_width;
	 bool previous_force_byte_index = force_byte_index;

	AST *write_address_node = NULL;
	
	/*
	// O acesso indexado determina sua própria largura.
	if(node->value == TYPE_BYTE)
	    pointer_read_width = 1;
	else if(node->value == TYPE_WORD)
	    pointer_read_width = 2;
     
    int access_pointer_width = pointer_read_width;
	*/
	
	ExprWidth previous_expression_width = expression_width;
	
	bool force_word_array_byte_index = 	node->value == TYPE_WORD && node->right &&
    									node->right->type == NODE_ADD &&
    									node->right->right &&
										node->right->right->type == NODE_SHT_LEFT &&
    									node->right->right->left &&
    									infer_eval_width(node->right->right->left) == WIDTH_BYTE;
    
     if(node->right->ident){
        var = find_vars(node->right->ident);
        if(var == -1){
            if(error_code == ERR_NONE){
     			error_code = ERR_UNEXPECTED_TOKEN;
     			error_line = peek()->line;
      		}
      		printf("Error: Undeclared variable '%s'!\n", node->right->ident);
      		return 0;          
        }
        isGlobal = scope_var->var[var].scope == GLOBAL;
        isParam = scope_var->var[var].scope == PARAM;
        isWord = scope_var->var[var].type == TYPE_WORD;
        isLocalParam = isParam && scope_var->var[var].param_mode == PARAM_SCOPE_LOCAL;
        isAutoParam = isParam && scope_var->var[var].param_mode == PARAM_SCOPE_AUTO;
                
        word_prev = word_decl;
		word_decl = isWord;
        offset = (isParam) ? -scope_var->var[var].addr : scope_var->var[var].addr;
        if(!isWord && isGlobal){
            if(error_code == ERR_NONE){
                error_code = ERR_UNEXPECTED_TOKEN;
  			    error_line = peek()->line;
   		    }
   		    printf("Error: Expected WORD, but '%s' is BYTE!\n", node->right->ident);
            return 0;   
        }
     }else if(node->right->type == NODE_NUM){
           isGlobal = true;
           isWord = true;
           word_prev = word_decl;
           word_decl = isWord;  
     }else if(node->right->type != NODE_POINTER){
			AST *expr = node->right;
    		while(expr->type != NODE_IDENT && expr->type != NODE_NUM){
        		if(expr->type == NODE_POINTER || expr->type == NODE_ADDRESS){
           			isLocalAddr = expr->type == NODE_ADDRESS || isLocalAddr;
           			if(expr->type == NODE_ADDRESS)
           				write_address_node = expr;
           				
					expr = expr->right;
					continue;
				}
           		expr = expr->left;
			}
			if(expr->type == NODE_NUM){
           		isGlobal = true;
			}else{
           		int idx = find_vars(expr->ident);
           		if(idx == -1){
	                if(error_code == ERR_NONE){
	        			error_code = ERR_UNEXPECTED_TOKEN;
	        			error_line = peek()->line;
	        		}
	        		printf("Error: Undeclared variable '%s'!\n", expr->ident);
	        		return 0;          
            	}
            	isGlobal = scope_var->var[idx].scope == GLOBAL;
	            isParam = scope_var->var[idx].scope == PARAM || scope_var->var[idx].scopeval == PARAM;
	            isAutoParam = isParam && scope_var->var[idx].param_mode == PARAM_SCOPE_AUTO;
	            isWord = scope_var->var[idx].type == TYPE_WORD; 
				
				
	            isLocalAddr = isLocalAddr && !isGlobal;
	            word_prev = word_decl;
	            word_attr = word_decl;
	            word_decl = isWord && !isLocalAddr;
	            offset = (isParam) ? -scope_var->var[idx].addr : scope_var->var[idx].addr;
			}
     }
   	
   	// O acesso indexado determina sua própria largura,
	// exceto para AUTO, cuja largura vem da inferência externa.
	if(!isAutoParam){
	
	    if(node->value == TYPE_BYTE)
	        pointer_read_width = 1;
	    else if(node->value == TYPE_WORD)
	        pointer_read_width = 2;
	}
	
	int access_pointer_width = pointer_read_width;

   	force_byte_index = previous_force_byte_index || force_word_array_byte_index;
        
    // Acesso a variável local pertencente ao chamador.
    if(isLocalParam && !isLocalAddr){

        // Nesta primeira etapa, implementamos somente leitura.
        // A escrita será tratada separadamente em gen_io_write().
        
        if(is_assign){
            set_error(ERR_IMCOMPATIBLE_TYPE);
            return 0;
        }
		
        // Recupera o offset BYTE do parâmetro LOCAL.
        EMIT_CODE(" STD %d\r\n", scope_var->var[var].addr);
        EMIT_CODE(" ABP\r\n");

        // Preserva o offset enquanto BP é temporariamente alterado.
        EMIT_CODE(" LD R%d\r\n", rx + 1);

        // Executa a leitura no frame do chamador.
		read_local_caller_pointer(rx + 1, pointer_read_width == 2, rx);

        // Restaura o contexto do gerador.
        word_decl = previous_word_decl;
        word_attr = (pointer_read_width == 2);
        force_byte_index = previous_force_byte_index;
        pointer_read_width = previous_pointer_read_width;

        return 1;
    }


   	if(!isLocalAddr){
   		//ExprWidth previous_expression_width = expression_width;
		expression_width = WIDTH_WORD;
		gen(node->right, false, rx);
		expression_width = previous_expression_width;	
	}else{
	    expression_width = WIDTH_BYTE;
	    pointer_read_width = 1;
		
	    //gen(node->right, false, rx);
	    
	    AST *previous_write_address_context = write_address_context;

		write_address_context = (is_assign)
		    ? write_address_node
		    : NULL;
		
		gen(node->right, false, rx);
		
		write_address_context = previous_write_address_context;
	    
	    expression_width = previous_expression_width;
	    pointer_read_width = access_pointer_width;
	}
	
	force_byte_index = previous_force_byte_index;
	
	// -------------------------------------------------
	// AUTO: identifica se o endereço recebido é GLOBAL
	// ou LOCAL através do bit 7 do byte alto.
	// -------------------------------------------------
	
	/*
	if(isAutoParam){
	
		// ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		EMIT_CODE(" STD 0x80\r\n");
		EMIT_CODE(" LD R%d\r\n", rx + 1);
		
	    // Recupera o byte alto do endereço.
	    // gen(node->right) já colocou esse byte na pilha.
		EMIT_CODE(" POPD\r\n");
	
	    // Testa o marcador de endereço LOCAL.
	    EMIT_CODE(" AND R%d\r\n", rx + 1);
	
	    // Bit 7 = 0: endereço GLOBAL.
	    EMIT_CODE(" JZ @+7\r\n");
	
	    // -------------------------------------------------
	    // Caminho LOCAL
	    // -------------------------------------------------
	
	    EMIT_CODE(" ED\r\n");
	    EMIT_CODE(" STD 2\r\n");
	
	    // Pula o caminho GLOBAL.
	    EMIT_CODE(" JP @+5\r\n");
	
	    // -------------------------------------------------
	    // Caminho GLOBAL
	    // -------------------------------------------------
	
	    EMIT_CODE(" ED\r\n");
	    EMIT_CODE(" STD 1\r\n");
	    // ++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
		
		// Simula byte alto 0x80 em R0.
		EMIT_CODE(" STD 0x80\r\n");
		EMIT_CODE(" LD R0\r\n");
		
		AutoDispatchLabels dispatch;
		
		gen_auto_dispatch_begin(R0, R1, &dispatch);
		
		EMIT_CODE(" ED\r\n");
		// Marcador LOCAL.
		EMIT_CODE(" STD 2\r\n");
		
		gen_auto_dispatch_local_end(dispatch);
		
		EMIT_CODE(" ED\r\n");
		// Marcador GLOBAL.
		EMIT_CODE(" STD 1\r\n");
		
		gen_auto_dispatch_end(dispatch);
	    
		// Restaura o contexto do gerador.
	    word_decl = previous_word_decl;
	
	    if(is_assign)
	        word_attr = previous_word_attr;
	    else
	        word_attr = (pointer_read_width == 2);
	
	    pointer_read_width = previous_pointer_read_width;
	
	    return 1;
	}
	*/
	
	/*
	if(isAutoParam){
	
	    // Nesta etapa implementamos somente leitura.
	    if(is_assign){
	        set_error(ERR_IMCOMPATIBLE_TYPE);
	        return 0;
	    }
	
	    int low_rx  = rx + 1;
	    int high_rx = rx + 2;
	    int mask_rx = rx + 3;
	
	    if(mask_rx > 7){
	        set_error(ERR_UNEXPECTED_TOKEN);
	        return 0;
	    }
	
	    AutoDispatchLabels dispatch;
	
	    if(!gen_auto_dispatch_begin_stack(low_rx, high_rx, mask_rx, &dispatch)){
	        return 0;
	    }
	
	    // -------------------------------------------------
	    // CAMINHO LOCAL
	    // -------------------------------------------------
	
	    // Recupera o offset da variável local.
	    EMIT_CODE(" STL R%d\r\n", low_rx);
	
	    // Lê no frame do chamador.
	    read_local_caller_pointer(low_rx, pointer_read_width == 2, rx);
	
	    gen_auto_dispatch_local_end(dispatch);
	
	    // -------------------------------------------------
	    // CAMINHO GLOBAL
	    // -------------------------------------------------
	
	    // Reconstrói o endereço:
	    // byte baixo em DR e byte alto na pilha.
	    EMIT_CODE(" STL R%d\r\n", low_rx);
	    EMIT_CODE(" PUSH R%d\r\n", high_rx);
	
	    // Lê através do endereço global.
	    read_global_pointer(pointer_read_width == 2);
	
	    gen_auto_dispatch_end(dispatch);
	
	    // Restaura o contexto do gerador.
	    word_decl = previous_word_decl;
	
	    if(is_assign)
	        word_attr = previous_word_attr;
	    else
	        word_attr = (pointer_read_width == 2);
	
	    pointer_read_width = previous_pointer_read_width;
	
	    return 1;
	}
	*/
	
	if(isAutoParam){
	
	    int low_rx  = rx + 1;
	    int high_rx = rx + 2;
	    int mask_rx = rx + 3;
	
	    if(mask_rx > 7){
	        set_error(ERR_UNEXPECTED_TOKEN);
	        return 0;
	    }
	
	    AutoDispatchLabels dispatch;
	
	    if(!gen_auto_dispatch_begin_stack(low_rx, high_rx, mask_rx, &dispatch)){
	        return 0;
	    }
	
	    // -------------------------------------------------
	    // ESCRITA AUTO
	    // -------------------------------------------------
	
	    if(is_assign){
	
	        // =============================================
	        // CAMINHO LOCAL
	        // =============================================
	
	        if(pointer_read_width == 2){

			    // Recupera o byte baixo do valor.
			    EMIT_CODE(" POPD\r\n");
			    EMIT_CODE(" LD R2\r\n");
			
			    // Recupera o byte alto do valor.
			    // R3 está livre após o despacho.
			    EMIT_CODE(" POPD\r\n");
			    EMIT_CODE(" LD R%d\r\n", mask_rx);
			
			}else{
	
	            // Recupera o BYTE a ser escrito.
	            EMIT_CODE(" POPD\r\n");
	            EMIT_CODE(" LD R2\r\n");
	        }
	
	        // Escreve no frame do chamador.
	        write_local_caller_pointer(low_rx, pointer_read_width == 2, mask_rx);
	        gen_auto_dispatch_local_end(dispatch);
	
	        // =============================================
	        // CAMINHO GLOBAL
	        // =============================================
	
	        // Reconstrói o endereço global.
	        EMIT_CODE(" STL R%d\r\n", low_rx);
	        EMIT_CODE(" OUT P1\r\n");
	
	        EMIT_CODE(" STL R%d\r\n", high_rx);
	        EMIT_CODE(" OUT P0\r\n");
	
	        // Escreve o conteúdo.
	        if(pointer_read_width == 2)
	            write_global_word();
	        else
	            write_global_byte();
	
	        gen_auto_dispatch_end(dispatch);
	
	    }else{
	
	        // =============================================
	        // LEITURA AUTO (já validada anteriormente)
	        // =============================================
	
	        // CAMINHO LOCAL
	        EMIT_CODE(" STL R%d\r\n", low_rx);
	
	        read_local_caller_pointer(low_rx, pointer_read_width == 2, rx);
	        gen_auto_dispatch_local_end(dispatch);
	
	        // CAMINHO GLOBAL
	        EMIT_CODE(" STL R%d\r\n", low_rx);
	        EMIT_CODE(" PUSH R%d\r\n", high_rx);
	
	        read_global_pointer(pointer_read_width == 2);
	
	        gen_auto_dispatch_end(dispatch);
	    }
	
	    // Restaura o contexto do gerador.
	    word_decl = previous_word_decl;
	
	    if(is_assign)
	        word_attr = previous_word_attr;
	    else
	        word_attr = (pointer_read_width == 2);
	
	    pointer_read_width = previous_pointer_read_width;
	
	    return 1;
	}

   	 if((isGlobal || isWord) && !isLocalAddr){
         if(!is_assign)
        	read_global_pointer(pointer_read_width == 2);
     }else if(isParam){
	    if(isLocalAddr){
	
	        (pointer_read_width == 2) ? read_param_pointer_word(rx)
	                                  : read_param_pointer_byte();
	
	        isLocalAddr = false;
	
	    }else{
	        read_param_pointer_byte();
	    }
	}else{
		if(isLocalAddr){
			if(!is_assign)
        		read_local_pointer(pointer_read_width == 2, rx);
			isLocalAddr = false;
		}else{
			read_local_pointer_byte();	
		}
     }
     
     word_decl = previous_word_decl;

	if(is_assign)
	    word_attr = previous_word_attr;
	else
	    word_attr = (pointer_read_width == 2);
    
    pointer_read_width = previous_pointer_read_width;
    
    return 1;
}

int gen_io_address(AST *node, bool is_assign, int rx){
	char *address = node->right->ident;
	is_param = false;
	if(address){
		bool isGlobal = false;
     	bool isWord = false;
     	bool isParam = false;
     	int offset = 0;
     	
     	int var = find_vars(address);
        if(var == -1){
        	int func = find_function(address);
        	if(func == -1){
        		if(error_code == ERR_NONE){
	     			error_code = ERR_UNEXPECTED_TOKEN;
	     			error_line = peek()->line;
	      		}
	      		printf("Error: Undeclared variable '%s'!\n", address);
	      		return 0;
			}
			isGlobal = true;
	        isWord = true;
        }else{
        	isGlobal = scope_var->var[var].scope == GLOBAL;
	        isParam = scope_var->var[var].scope == PARAM;
	        isWord = scope_var->var[var].type == TYPE_WORD;
	        offset = scope_var->var[var].addr;
	        is_param = isParam;
		}
		
		if(isGlobal){
			read_address_ident(node->right);
		}else{
			word_decl = false;
			//if(scope_var->var[var].is_array && (node == write_address_context || scope_var->var[var].type == TYPE_BYTE))
        	//if(scope_var->var[var].type == TYPE_BYTE || (scope_var->var[var].is_array && node == write_address_context))
			if(
			    (scope_var->var[var].is_array &&
			     (node == write_address_context ||
			      scope_var->var[var].type == TYPE_BYTE))
			    ||
			    (!scope_var->var[var].is_array &&
			     scope_var->var[var].scope == LOCAL &&
			     scope_var->var[var].type == TYPE_BYTE)
			)
				offset++;
			
			//read_local_address(offset);
			// AUTO_CHANGED
			if(current_param_mode == PARAM_SCOPE_AUTO && !scope_var->var[var].is_array){
			    read_local_auto_address(offset);
			}else{
			    read_local_address(offset);
			}
			
		}
	}else{
		gen(node->right, is_assign, rx);
	}
	return 1;
}

void gen_branch_eqdiff(int type, const char* state[]){
	int off_true = 5;
	int off_false = 4;
	
	EMIT_CODE(" JZ @+%d\r\n", (type == NODE_EQUAL) ? off_true : off_true + 1);
    EMIT_CODE(" %s\r\n", (type == NODE_EQUAL) ? state[FALSE_INDEX] : state[TRUE_INDEX]);
    EMIT_CODE(" JP @+%d\r\n", (type == NODE_EQUAL) ? off_false : off_false - 1);
    EMIT_CODE(" %s\r\n", (type == NODE_EQUAL) ? state[TRUE_INDEX] : state[FALSE_INDEX]);
}

void gen_branch_geqlt(int type, const char* state[]){
	int off_true = 5;
	int off_false = 4;
	
	EMIT_CODE(" JC @+%d\r\n", (type == NODE_GREAT_EQ) ? off_true : off_true + 1);
    EMIT_CODE(" %s\r\n", (type == NODE_GREAT_EQ) ? state[FALSE_INDEX] : state[TRUE_INDEX]);
    EMIT_CODE(" JP @+%d\r\n", (type == NODE_GREAT_EQ) ? off_false : off_false - 1);
    EMIT_CODE(" %s\r\n", (type == NODE_GREAT_EQ) ? state[TRUE_INDEX] : state[FALSE_INDEX]);
}

void gen_branch_leqgt(int type, const char* state[]){
	int off_true_1 = 6;
	int off_true_2 = 4;
	int off_false = 5;
	
	EMIT_CODE(" JC @+%d\r\n", (type == NODE_LESS_EQ) ? off_true_1 : off_true_1 - 1);
    EMIT_CODE(" %s\r\n", (type == NODE_LESS_EQ) ? state[TRUE_INDEX] : state[FALSE_INDEX]);
    EMIT_CODE(" JP @+%d\r\n", (type == NODE_LESS_EQ) ? off_false : off_false + 1);
    EMIT_CODE(" JZ @-%d\r\n", (type == NODE_LESS_EQ) ? off_true_2 : off_true_2 - 1);
    EMIT_CODE(" %s\r\n", (type == NODE_LESS_EQ) ? state[FALSE_INDEX] : state[TRUE_INDEX]);
}

void gen_relational(AST *node, bool is_assign, int rx, int type, const char* cond[]){
	bool is_neg_compare = type == NODE_LESS && node->right->type == NODE_NUM && node->right->value == 0;
	if(is_neg_compare){
		node->right->value = (expression_width == WIDTH_BYTE) ? 0x80 : 0x8000;
		gen_math(node, is_assign, rx, NODE_AND_BIT);
	}else{
		gen_math(node, is_assign, rx, NODE_COMP);
	}
	if(type == NODE_EQUAL || type == NODE_DIFF || is_neg_compare)
		gen_branch_eqdiff(type, cond);
	else if(type == NODE_GREAT_EQ || type == NODE_LESS)
		gen_branch_geqlt(type, cond);
	else{
		gen_branch_leqgt(type, cond);
	}
	
	if(expression_width == WIDTH_WORD){
		if(type == NODE_EQUAL){
			EMIT_CODE(" JZ @+14\r\n");
		}else if(type == NODE_DIFF){
			EMIT_CODE(" JZ @+4\r\n");
			EMIT_CODE(" JP @+14\r\n");
		}else if(type == NODE_GREAT_EQ || type == NODE_LESS || 
				 type == NODE_LESS_EQ || type == NODE_GREAT){
			EMIT_CODE(" LD R%d\r\n", rx);
		}
		
		EMIT_CODE(" POPD\r\n");
		EMIT_CODE(" POP R%d\r\n", ++rx);
		if(type == NODE_EQUAL || type == NODE_DIFF){
			EMIT_CODE(" PUSH R%d\r\n", rx);
			EMIT_CODE(" PUSH R%d\r\n", rx);	
		}
		EMIT_CODE(" %s R%d\r\n", math_operation[NODE_COMP], rx--);
		
		if(type == NODE_EQUAL || type == NODE_DIFF){
			gen_branch_eqdiff(type, cond_state);
			EMIT_CODE(" POP R%d\r\n", rx + 1);
			EMIT_CODE(" POP R%d\r\n", rx + 1);
		}else{
			bool is_geq = type == NODE_GREAT_EQ || type == NODE_GREAT;
			EMIT_CODE(" JZ @+%d\r\n", ((is_geq) ? 9 : 11));
			if(is_geq)	EMIT_CODE(" STD 1\r\n");
			EMIT_CODE(" JC @+%d\r\n", ((is_geq) ? 6 : 6));
			if(!is_geq) {
				EMIT_CODE(" STD 1\r\n");
				EMIT_CODE(" JP @+6\r\n");
			}
			EMIT_CODE(" CDR\r\n");
			EMIT_CODE(" JP @+3\r\n");
			EMIT_CODE(" STL R%d\r\n", rx);
		}
	}	
}


int gen_functions_call(AST *node, bool is_assign, int rx){
	bool is_paren_open = strcmp(node->ident, "(") == 0;
	int function_idx = -1;
	
	if(!node->value && node->ident && !is_paren_open){
		function_idx = find_function(node->ident);
		if (function_idx == -1) {
			int idx = find_vars(node->ident);
			if(idx == -1){
			    printf("[error] function '%s' not declared\n", node->ident);
			    return 0;
			}
		}
	}
		
	if(is_paren_open){
		//read_global_word();
		bool old_word_decl = word_decl;

	    // O destino de uma chamada indireta é um WORD.
	    word_decl = true;
	
		//printf("Call target node: %d\n", node->left ? node->left->type : -1);
       
	    // Gera a expressão que identifica o destino da chamada.
	    if (!node->left) {
	        printf("[error] missing indirect call target\n");
	        word_decl = old_word_decl;
	        return 0;
	    }
	
	    int ok = gen(node->left, false, rx);
	
	    word_decl = old_word_decl;
	
	    if (!ok)
	        return 0;
		
		EMIT_CODE(" PUSHD\r\n");
		EMIT_CODE(" POP R%d\r\n", ++rx);
		EMIT_CODE(" POP R%d\r\n", ++rx);
		EMIT_CODE(" STD 0x%02X\r\n", (1 << 6) | ((rx & 0x07) << 3) | (rx - 1 & 0x07));
	    EMIT_CODE(" IDC\r\n");
		EMIT_CODE(" DECR\r\n");
	}
			
	// push argumentos (ordem inversa)
	for (int i = node->arg_count - 1; i >= 0; i--) {
		// CHANGE
		
		ExprWidth old_width = expression_width;
	    bool old_word_decl = word_decl;
	    int old_pointer_width = pointer_read_width;
		
		ParamScopeMode param_mode = PARAM_SCOPE_GLOBAL;

		if(function_idx >= 0 && i < functab[function_idx].param_count)
		    param_mode = functab[function_idx].param_modes[i];
		    
		if(param_mode == PARAM_SCOPE_GLOBAL && functab[function_idx].explicit_globals[i]){
		    AST *arg = node->args[i];
		
		    if(arg->type != NODE_ADDRESS || !arg->right || arg->right->type != NODE_IDENT 
				|| !arg->right->ident){
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		
		    int var = find_vars(arg->right->ident);
		
		    if(var == -1 || scope_var->var[var].scope != GLOBAL || scope_var->var[var].is_array){	
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		}
		
		if(param_mode == PARAM_SCOPE_LOCAL){
		    AST *arg = node->args[i];
		
		    if(arg->type != NODE_ADDRESS ||
		       !arg->right ||
		       arg->right->type != NODE_IDENT ||
		       !arg->right->ident){
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		
		    int var = find_vars(arg->right->ident);

		    if(var == -1 ||
		       scope_var->var[var].scope != LOCAL ||
		       scope_var->var[var].is_array){
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		}
		
		// AUTO_CHANGED
		if(param_mode == PARAM_SCOPE_AUTO){
		
		    AST *arg = node->args[i];
		
		    // AUTO aceita somente &identificador.
		    if(arg->type != NODE_ADDRESS ||
		       !arg->right ||
		       arg->right->type != NODE_IDENT ||
		       !arg->right->ident){
		
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		
		    // AUTO precisa receber um parâmetro WORD.
		    if(function_idx < 0 ||
		       i >= functab[function_idx].param_count ||
		       functab[function_idx].param_types[i] != TYPE_WORD){
		
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		
		    int var = find_vars(arg->right->ident);
		
		    if(var == -1 ||
		       scope_var->var[var].is_array ||
		       (scope_var->var[var].scope != GLOBAL &&
		        scope_var->var[var].scope != LOCAL)){
		
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		
		    // O tipo apontado deve ser consistente entre chamadas.
		    VarType pointee = scope_var->var[var].type;
		
		    if(functab[function_idx].pointee_types[i] == 0){
		
		        functab[function_idx].pointee_types[i] = pointee;
		
		    }else if(functab[function_idx].pointee_types[i] != pointee){
		
		        set_error(ERR_IMCOMPATIBLE_TYPE);
		        return 0;
		    }
		}

		// era arg_less_param na condicional
	    if (node->arg_types) {
	
	        //VarType ptype = functab[function_idx].param_types[i];
	        
			VarType ptype = node->arg_types[i];
	        expression_width =
	            (ptype == TYPE_WORD) ? WIDTH_WORD : WIDTH_BYTE;
	
	        word_decl = (ptype == TYPE_WORD);
	
	        pointer_read_width =
	            (ptype == TYPE_WORD) ? 2 : 1;
	    }
	
		/*
	    is_param = true;
	    int ok = gen(node->args[i], is_assign, rx);
	    is_param = false;
		*/
		
		ParamScopeMode old_param_mode = current_param_mode;

		current_param_mode = param_mode;
		
		is_param = true;
		
		int ok = gen(node->args[i], is_assign, rx);
		
		is_param = false;
		current_param_mode = old_param_mode;

	    if (!ok) {
	        expression_width = old_width;
	        word_decl = old_word_decl;
	        pointer_read_width = old_pointer_width;
	        return 0;
	    }
	
	    EMIT_CODE(" PUSHD\r\n");
	    
	    //printf("[TRACE 1] Argumento empilhado\n"); // TRACE
	
	    expression_width = old_width;
	    word_decl = old_word_decl;
	    pointer_read_width = old_pointer_width;
	}
	
	is_param = false;
			
	if(is_paren_open){
		EMIT_CODE(" STD (@+8) >> 8\r\n");
		EMIT_CODE(" PUSHD\r\n");
		EMIT_CODE(" STD (@+5) & 0xFF\r\n");
		EMIT_CODE(" PUSHD\r\n");
		    	
		EMIT_CODE(" PUSH R%d\r\n", rx--);
		EMIT_CODE(" PUSH R%d\r\n", rx--);
		EMIT_CODE(" RET\r\n");
	}else{
		EMIT_CODE(" CALL %s\r\n", node->ident);
	}
	
	bool return_word = (function_idx >= 0 && function_idx < funccount) 
													? functab[function_idx].ret_type == TYPE_WORD
													: false;
	if(node->arg_count){
		EMIT_CODE(" LD R%d\r\n", rx);
		EMIT_CODE(" STD %d\r\n SSP\r\n", -(node->arg_bytes));
		if(return_word){		
			EMIT_CODE(" PUSHB\r\n PUSHS\r\n POPB\r\n");	
			EMIT_CODE(" STD %d\r\n SBP\r\n", node->arg_bytes + 6);
			EMIT_CODE(" POPB\r\n");
			EMIT_CODE(" PUSHD\r\n");
		}	
		EMIT_CODE(" STL R%d\r\n", rx);
	}else if(return_word){
		EMIT_CODE(" LD R%d\r\n", rx);
		EMIT_CODE(" PUSHB\r\n PUSHS\r\n POPB\r\n");
		EMIT_CODE(" STD %d\r\n SBP\r\n", node->arg_bytes + 6);
		EMIT_CODE(" POPB\r\n");
		EMIT_CODE(" PUSHD\r\n");
		EMIT_CODE(" STL R%d\r\n", rx);
	}
	
	return 1;
}

int gen_string (AST* node){
	EMIT_CODE(" JP @+%d\r\n", 3+strlen(node->ident));
	EMIT_CODE(" DB \"%s\",0\r\n", node->ident);
	EMIT_CODE(" STD (@-%d) >> 8\r\n", strlen(node->ident)+1);	// MOD HERE
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STD (@-%d) & 0xFF\r\n", strlen(node->ident)+4);
	//args++;
	return 1;	
}

int gen_negative(AST* node, bool is_assign, int rx){
	EMIT_CODE(" STD 1\r\n");
	EMIT_CODE(" LD R%d\r\n", rx);
	gen_math(node, is_assign, ++rx, NODE_NOT_BIT);
	EMIT_CODE(" %s R%d\r\n", math_operation[NODE_ADD], --rx);
	return 1;
}

void gen_stack_regularization(){
	int alloc_size = 0;
	Scope *currscope = current_scope;
	while (currscope != NULL) {
		if(currscope->allocs)
			alloc_size += currscope->allocs;
		if(currscope->type == STMT_WHILE)
			break;
		currscope = currscope->parent;
	}
				
	if(alloc_size)
		EMIT_CODE(" STD %d\r\n SSP\r\n", -alloc_size);	
}

int get_param_pointee_type(const char *param_name){

    if(!function || !param_name)
        return 0;

    int func_idx = find_function(function);

    if(func_idx == -1)
        return 0;

    int var = find_vars(param_name);

    if(var == -1 ||
       scope_var->var[var].scope != PARAM)
        return 0;

    int offset = 4;

    for(int i = 0; i < functab[func_idx].param_count; i++){

        if(offset == scope_var->var[var].addr)
            return functab[func_idx].pointee_types[i];

        offset += functab[func_idx].param_types[i];
    }

    return 0;
}

ExprWidth infer_node_width(AST *node){

    if(!node)
        return WIDTH_BYTE;

    switch(node->type){

        case NODE_IDENT:{
            if(!node->ident)
                return WIDTH_BYTE;

            int var = find_vars(node->ident);

            if(var == -1)
                return WIDTH_BYTE;

            return scope_var->var[var].type == TYPE_WORD
                ? WIDTH_WORD
                : WIDTH_BYTE;
        }

        case NODE_NUM:
            return (node->value > 0xFF || node->value < 0)
                ? WIDTH_WORD
                : WIDTH_BYTE;

        case NODE_STRING:
        case NODE_ADDRESS:
            return WIDTH_WORD;

		case NODE_CALL: {
		    int func_idx = find_function(node->ident);
		
		    if(func_idx != -1)
		        return functab[func_idx].ret_type == TYPE_WORD
		            ? WIDTH_WORD
		            : WIDTH_BYTE;
		
		    return WIDTH_BYTE;
		}
        
		case NODE_POINTER:
		
		    // Acesso indexado: o tipo já está definido
		    // pelo elemento do vetor.
		    if(node->value == TYPE_BYTE)
		        return WIDTH_BYTE;
		
		    if(node->value == TYPE_WORD)
		        return WIDTH_WORD;
			
			// Tipo propagado pelo parâmetro.
			/*
		    if(node->right &&
		       node->right->type == NODE_IDENT &&
		       node->right->ident){
		
		        int pointee_type =
		            get_param_pointee_type(node->right->ident);
		
		        if(pointee_type == TYPE_WORD)
		            return WIDTH_WORD;
		
		        if(pointee_type == TYPE_BYTE)
		            return WIDTH_BYTE;
		    }
		    */
		    AST *base_ident = find_pointer_base_ident(node->right);

			if(base_ident && base_ident->ident){
			
			    int pointee_type = get_param_pointee_type(base_ident->ident);
			
			    if(pointee_type == TYPE_WORD)
			        return WIDTH_WORD;
			
			    if(pointee_type == TYPE_BYTE)
			        return WIDTH_BYTE;
			}
    
		    // Ponteiros convencionais continuam utilizando
		    // o contexto de leitura existente.
		    return pointer_read_width == 2
		        ? WIDTH_WORD
		        : WIDTH_BYTE;

        case NODE_NOT:
		    return WIDTH_BYTE;
		
		case NODE_NOT_BIT:
		case NODE_NEG:
		    return infer_node_width(node->right);

        case NODE_EQUAL:
        case NODE_DIFF:
        case NODE_LESS:
        case NODE_GREAT:
        case NODE_LESS_EQ:
        case NODE_GREAT_EQ:
        case NODE_AND:
        case NODE_OR:
            return WIDTH_BYTE;
        case NODE_INC:
        case NODE_DEC:
            return infer_node_width(node->left);

        default:{
            ExprWidth left = infer_node_width(node->left);
            ExprWidth right = infer_node_width(node->right);

            return (left == WIDTH_WORD || right == WIDTH_WORD)
                ? WIDTH_WORD
                : WIDTH_BYTE;
        }
    }
}

ExprWidth infer_eval_width(AST *node){

    if(!node)
        return WIDTH_BYTE;

    switch(node->type){

        // ! produz BYTE, mas avalia o operando na largura original.
        case NODE_NOT:
            return infer_eval_width(node->right);

        // Comparações produzem BYTE, mas precisam avaliar
        // os dois operandos na maior largura necessária.
        case NODE_EQUAL:
        case NODE_DIFF:
        case NODE_LESS:
        case NODE_GREAT:
        case NODE_LESS_EQ:
        case NODE_GREAT_EQ:
            return (
                infer_node_width(node->left) == WIDTH_WORD ||
                infer_node_width(node->right) == WIDTH_WORD
            ) ? WIDTH_WORD : WIDTH_BYTE;

        // AND e OR lógicos também produzem BYTE.
        /*
        case NODE_AND:
        case NODE_OR:
            return (
                infer_eval_width(node->left) == WIDTH_WORD ||
                infer_eval_width(node->right) == WIDTH_WORD
            ) ? WIDTH_WORD : WIDTH_BYTE;
		*/
		// AND e OR lógicos sempre produzem BYTE.
		case NODE_AND:
		case NODE_OR:
		    return WIDTH_BYTE;
        default:
            return infer_node_width(node);
    }
}

void infer_pointer_reads(AST *node, ExprWidth expected){

    if(!node)
        return;

    if(node->type == NODE_POINTER){

        pointer_read_width = expected;
        return;
    }

    switch(node->type){

        case NODE_NOT:
            infer_pointer_reads(
                node->right,
                infer_eval_width(node->right)
            );
            return;

        case NODE_EQUAL:
        case NODE_DIFF:
        case NODE_LESS:
        case NODE_GREAT:
        case NODE_LESS_EQ:
        case NODE_GREAT_EQ: {
			/*
            infer_pointer_reads(
                node->left,
                infer_node_width(node->right)
            );

            infer_pointer_reads(
                node->right,
                infer_node_width(node->left)
            );
			*/
			ExprWidth left_width = infer_node_width(node->right);
		    ExprWidth right_width = infer_node_width(node->left);
		
		    // Se o contexto exige WORD, propaga essa largura
		    // para os ponteiros presentes nos operandos.
		    if(expected == WIDTH_WORD){
		        left_width = WIDTH_WORD;
		        right_width = WIDTH_WORD;
		    }
		
		    infer_pointer_reads(node->left, left_width);
		    infer_pointer_reads(node->right, right_width);
            return;
		}
		
        default: {

            ExprWidth width = infer_node_width(node);

            if(expected == WIDTH_WORD)
                width = WIDTH_WORD;

            infer_pointer_reads(node->left, width);
            infer_pointer_reads(node->right, width);

            return;
        }
    }
}

ExprWidth infer_expr_width(AST *node){

    if(!node)
        return WIDTH_BYTE;

    // A comparação precisa considerar a largura dos operandos,
    // e não a largura do resultado booleano.
    switch(node->type){

        case NODE_EQUAL:
        case NODE_DIFF:
        case NODE_LESS:
        case NODE_GREAT:
        case NODE_LESS_EQ:
        case NODE_GREAT_EQ:
            return (
                infer_node_width(node->left) == WIDTH_WORD ||
                infer_node_width(node->right) == WIDTH_WORD
            ) ? WIDTH_WORD : WIDTH_BYTE;

        default:
            return infer_node_width(node);
    }
}

void gen_zero_extend_word(int rx){

    // Preserva o resultado BYTE.
    EMIT_CODE(" LD R%d\r\n", rx);

    // Gera o byte alto zero e empilha.
    EMIT_CODE(" CDR\r\n");
    EMIT_CODE(" PUSHD\r\n");

    // Restaura o byte baixo.
    EMIT_CODE(" STL R%d\r\n", rx);

    word_attr = true;
}

int eval(AST *node, bool* state) {
	if(*state){
	    switch (node->type) {
	        case NODE_NUM: 	 	 return node->value;
	        case NODE_ADD: 	 	 return eval(node->left, state) + eval(node->right, state);
	        case NODE_SUB: 	 	 return eval(node->left, state) - eval(node->right, state);
	        case NODE_MUL: 	 	 return eval(node->left, state) * eval(node->right, state);
	        case NODE_DIV: 	 	 {
	        	int num1 = eval(node->left, state);
	        	int num2 = eval(node->right, state);
	        	return (!num1 || !num2) ? 0 : (num1 / num2);
			}
	        case NODE_OR: 	 	 return eval(node->left, state) || eval(node->right, state);
	        case NODE_AND: 	 	 return eval(node->left, state) && eval(node->right, state);
	        case NODE_EQUAL: 	 return eval(node->left, state) == eval(node->right, state);
	        case NODE_DIFF:  	 return eval(node->left, state) != eval(node->right, state);
	        case NODE_LESS:  	 return eval(node->left, state) < eval(node->right, state);
	        case NODE_GREAT:   	 return eval(node->left, state) > eval(node->right, state);
	        case NODE_LESS_EQ: 	 return eval(node->left, state) <= eval(node->right, state);
	        case NODE_GREAT_EQ:  return eval(node->left, state) >= eval(node->right, state);
	        case NODE_OR_BIT: 	 return eval(node->left, state) | eval(node->right, state);
	        case NODE_XOR_BIT: 	 return eval(node->left, state) ^ eval(node->right, state);
	        case NODE_MOD: 		 {
	        	int num1 = eval(node->left, state);
	        	int num2 = eval(node->right, state);
	        	return (!num1 || !num2) ? 0 : (num1 % num2);
			}
	        case NODE_SHT_LEFT:  return eval(node->left, state) << eval(node->right, state);
	        case NODE_SHT_RIGHT: return eval(node->left, state) >> eval(node->right, state);
	        case NODE_AND_BIT: 	 return eval(node->left, state) & eval(node->right, state);
	        case NODE_NOT_BIT: 	 return ~eval(node->right, state);
	        case NODE_NOT: 		 return !eval(node->right, state);
	        case NODE_NEG:		 return -eval(node->right, state);
	        case NODE_EXP: 		 return (int)pow(eval(node->left, state), eval(node->right, state));
	        case NODE_IDENT: 	{	*state = false;	return 0;	}
			case NODE_POINTER: 	{ 	*state = false;	return 0;	}
			case NODE_ADDRESS: 	{ 	*state = false;	return 0;	}
			case NODE_ASSIGN:  	{
				if(!node->left->ident)	{	*state = false;	return 0;	}
				return eval(node->right, state);
			}
			case NODE_CALL: 	{	*state = false;	return 0;	}
			case NODE_STRING:	{	*state = false;	return 0;	}
			case NODE_INC:
	        case NODE_DEC: 		{	*state = false;return 0;	}
	    }
	}

    return 0;
}

int gen_incdec_ident(AST *node, bool is_assign, int rx){

    AST *target = node->left;

    // Somente identificadores escalares nesta etapa.
    if(!target || target->type != NODE_IDENT || !target->ident){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    if(is_assign){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    int var = find_vars(target->ident);

    if(var == -1){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    // Vetores serão tratados na próxima etapa.
    if(scope_var->var[var].is_array){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    bool isGlobal = scope_var->var[var].scope == GLOBAL;
    bool isParam  = scope_var->var[var].scope == PARAM;
    bool isWord   = scope_var->var[var].type == TYPE_WORD;

    int offset = scope_var->var[var].addr;

    bool isPostfix = node->value == 0;
    bool isIncrement = node->type == NODE_INC;

    GenContext previous_context = save_gen_context();

    expression_width = isWord ? WIDTH_WORD : WIDTH_BYTE;
    pointer_read_width = isWord ? 2 : 1;
    word_decl = isWord;
    word_attr = false;

    // R2 é utilizado pelas rotinas de escrita local e parâmetro.
    // Se rx > 2, R2 pode conter um valor ainda utilizado pela expressão.
    bool preserve_r2 = rx > 2;

    // -------------------------------------------------
    // BYTE
    // -------------------------------------------------

    if(!isWord){

        // Lê o valor original.
        if(!gen_io_read(target, false)){
            restore_gen_context(previous_context);
            return 0;
        }

        // Pós-fixo: preserva o valor original.
        if(isPostfix)
            EMIT_CODE(" PUSHD\r\n");

        if(preserve_r2)
            EMIT_CODE(" PUSH R2\r\n");

        // Preserva DR durante a configuração do IDC.
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" STD 0x80\r\n");
        EMIT_CODE(" IDC\r\n");
        EMIT_CODE(" POPD\r\n");

        if(isIncrement)
            EMIT_CODE(" INCR\r\n");
        else
            EMIT_CODE(" DECR\r\n");

        // Preserva o novo valor durante a gravação.
        EMIT_CODE(" PUSHD\r\n");

        if(isGlobal){

            write_address_ident(target);
            write_global_byte();

        }else if(isParam){

            write_param_byte(-offset);
            EMIT_CODE(" POPD\r\n");

        }else{

            write_local_byte(offset + 1);
            EMIT_CODE(" POPD\r\n");
        }

        if(preserve_r2)
            EMIT_CODE(" POP R2\r\n");

        // Pós-fixo: recupera o valor anterior.
        if(isPostfix)
            EMIT_CODE(" POPD\r\n");

    }

    // -------------------------------------------------
    // WORD
    // -------------------------------------------------

    else{

        // Escolhe um par de registradores livres.
        // O byte baixo fica no primeiro; o alto no segundo.
		int low_rx = rx == 2 ? rx + 1 : rx;
		int high_rx = rx == 1 ? rx + 2 : rx + 1;

        // Precisamos de dois registradores disponíveis.
        if(high_rx > 7){
            set_error(ERR_UNEXPECTED_TOKEN);
            restore_gen_context(previous_context);
            return 0;
        }

        if(preserve_r2)
            EMIT_CODE(" PUSH R2\r\n");

        // Lê WORD: byte alto na pilha e baixo em DR.
        if(!gen_io_read(target, false)){
            restore_gen_context(previous_context);
            return 0;
        }

        // Transfere o byte baixo para o registrador.
        EMIT_CODE(" LD R%d\r\n", low_rx);

        // Recupera o byte alto.
        EMIT_CODE(" POP R%d\r\n", high_rx);

        // Pós-fixo: reconstrói o valor original na pilha.
        if(isPostfix){

            EMIT_CODE(" STL R%d\r\n", high_rx);
            EMIT_CODE(" PUSHD\r\n");

            EMIT_CODE(" STL R%d\r\n", low_rx);
            EMIT_CODE(" PUSHD\r\n");
        }

        // Configura IDC:
        // low_rx  = byte baixo
        // high_rx = byte alto
        int idc = (1 << 6) | (high_rx << 3) | low_rx;

        EMIT_CODE(" STD 0x%02X\r\n", idc);
        EMIT_CODE(" IDC\r\n");

        // Incrementa ou decrementa o par WORD.
        if(isIncrement)
            EMIT_CODE(" INCR\r\n");
        else
            EMIT_CODE(" DECR\r\n");

        // Prepara o novo WORD para gravação.
        // Byte alto na pilha; byte baixo em DR.
        EMIT_CODE(" STL R%d\r\n", high_rx);
        EMIT_CODE(" PUSHD\r\n");

        EMIT_CODE(" STL R%d\r\n", low_rx);

        if(isGlobal){

            // A rotina global espera o byte baixo no topo
            // e o byte alto logo abaixo.
            EMIT_CODE(" PUSHD\r\n");

            write_address_ident(target);
            write_global_word();
            
        }else if(isParam){
            write_param_word(-offset);
        }else{
            write_local_word(offset + 1);
        }

        if(isPostfix){

            // Recupera o valor original:
            // primeiro baixo, depois alto.
            EMIT_CODE(" POP R%d\r\n", low_rx);
            EMIT_CODE(" POP R%d\r\n", high_rx);

            if(preserve_r2)
                EMIT_CODE(" POP R2\r\n");

            // Resultado pós-fixo:
            // byte alto na pilha e baixo em DR.
            EMIT_CODE(" STL R%d\r\n", high_rx);
            EMIT_CODE(" PUSHD\r\n");

            EMIT_CODE(" STL R%d\r\n", low_rx);

        }else{

            if(preserve_r2)
                EMIT_CODE(" POP R2\r\n");

            // Resultado prefixo: relê o novo valor.
            gen_io_read(target, false);
        }
    }

    restore_gen_context(previous_context);

    return 1;
}


typedef struct {
    bool isGlobal;
    bool isParam;
    bool isGlobalParam; // NOVO
    bool isLocalAddr;
    int offset;
} PointerTargetInfo;


int resolve_pointer_target(AST *target, PointerTargetInfo *info){

    if(!target || target->type != NODE_POINTER ||
       !target->right || !info)
        return 0;

    memset(info, 0, sizeof(PointerTargetInfo));

    AST *expr = target->right;

    if(expr->type == NODE_IDENT && expr->ident){

        int var = find_vars(expr->ident);

        if(var == -1)
            return 0;

        info->isGlobal = scope_var->var[var].scope == GLOBAL;
        info->isParam = scope_var->var[var].scope == PARAM ||
                        scope_var->var[var].scopeval == PARAM;
		
		info->isGlobalParam = 	info->isParam && scope_var->var[var].param_mode == PARAM_SCOPE_GLOBAL;
    
        info->offset = info->isParam
            ? -scope_var->var[var].addr
            : scope_var->var[var].addr;

        return 1;
    }

    if(expr->type == NODE_NUM){
        info->isGlobal = true;
        return 1;
    }

    while(expr &&
          expr->type != NODE_IDENT &&
          expr->type != NODE_NUM){

        if(expr->type == NODE_POINTER ||
           expr->type == NODE_ADDRESS){

            if(expr->type == NODE_ADDRESS)
                info->isLocalAddr = true;

            expr = expr->right;
        }
        else{
            expr = expr->left;
        }
    }

    if(!expr)
        return 0;

    if(expr->type == NODE_NUM){
        info->isGlobal = true;
        return 1;
    }

    if(expr->type != NODE_IDENT || !expr->ident)
        return 0;

    int var = find_vars(expr->ident);

    if(var == -1)
        return 0;

    info->isGlobal = scope_var->var[var].scope == GLOBAL;

    info->isParam = scope_var->var[var].scope == PARAM ||
                    scope_var->var[var].scopeval == PARAM;
	
    info->isLocalAddr = info->isLocalAddr && !info->isGlobal;

	info->isGlobalParam = 	info->isParam && scope_var->var[var].param_mode == PARAM_SCOPE_GLOBAL;
    							
    info->offset = info->isParam
        ? -scope_var->var[var].addr
        : scope_var->var[var].addr;

    return 1;
}


int gen_incdec_local_param_byte(AST *target, bool isPostfix, bool isIncrement, int rx){
    GenContext previous_context = save_gen_context();

    int var = find_vars(target->right->ident);

    if(var == -1){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    // Configura a leitura como BYTE.
    pointer_read_width = 1;
    expression_width = WIDTH_BYTE;
    word_decl = false;
    word_attr = false;

    // Lê o valor apontado pelo parâmetro LOCAL.
    if(!gen_io_pointer(target, false, rx)){
        restore_gen_context(previous_context);
        return 0;
    }

    // Pós-fixo: preserva o valor original.
    if(isPostfix)
        EMIT_CODE(" PUSHD\r\n");

    // Configura o IDC para operar sobre DR.
    EMIT_CODE(" PUSHD\r\n");
    EMIT_CODE(" STD 0x80\r\n");
    EMIT_CODE(" IDC\r\n");
    EMIT_CODE(" POPD\r\n");

    // Incrementa ou decrementa.
    if(isIncrement)
        EMIT_CODE(" INCR\r\n");
    else
        EMIT_CODE(" DECR\r\n");

    // Preserva o novo valor durante a gravação.
    EMIT_CODE(" PUSHD\r\n");

    // Escreve através do ponteiro LOCAL.
    if(!write_local_param_pointer(scope_var->var[var].addr, false, rx)){
        restore_gen_context(previous_context);
        return 0;
    }

    // Recupera o novo valor.
    EMIT_CODE(" POPD\r\n");

    // Pós-fixo: recupera o valor original.
    if(isPostfix)
        EMIT_CODE(" POPD\r\n");

    restore_gen_context(previous_context);

    return 1;
}

int gen_incdec_local_param_word(AST *target, bool isPostfix, bool isIncrement, int rx){
	GenContext previous_context = save_gen_context();
	
	int var = find_vars(target->right->ident);
	
	if(var == -1){
	    set_error(ERR_UNEXPECTED_TOKEN);
	    return 0;
	}
	
	// Mantém a leitura do ponteiro como WORD.
	pointer_read_width = 2;
	expression_width = WIDTH_WORD;
	word_decl = true;
	word_attr = true;
	
	int offset_rx = rx + 1;
	if(offset_rx == 2)	offset_rx++;
	int high_rx = offset_rx + 1;
	if(high_rx == 2)	high_rx++;
	
	if(high_rx > 7){
	    set_error(ERR_UNEXPECTED_TOKEN);
	    restore_gen_context(previous_context);
	    return 0;
	}
	
	// Lê o WORD apontado pelo parâmetro local.
	if(!gen_io_pointer(target, false, rx)){
	    restore_gen_context(previous_context);
	    return 0;
	}
	
	// Transfere os bytes para os registradores usados
	// pela rotina de incremento e gravação.
	EMIT_CODE(" LD R2\r\n");
	EMIT_CODE(" POP R%d\r\n", high_rx);
	
	// Preserva o WORD original no pós-fixo.
	if(isPostfix){
	    EMIT_CODE(" STL R%d\r\n", high_rx);
	    EMIT_CODE(" PUSHD\r\n");
	
	    EMIT_CODE(" STL R2\r\n");
	    EMIT_CODE(" PUSHD\r\n");
	}

	// Configura o IDC para operar sobre os dois bytes.
	
	int idc = (1 << 6) | (high_rx << 3) | 2;
	
	EMIT_CODE(" STD 0x%02X\r\n", idc);
	EMIT_CODE(" IDC\r\n");
	
	if(isIncrement)
	    EMIT_CODE(" INCR\r\n");
	else
	    EMIT_CODE(" DECR\r\n");
	
	// Preserva o novo WORD para a rotina de gravação.
	
	EMIT_CODE(" STL R2\r\n");
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STL R%d\r\n", high_rx);
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STL R2\r\n");
	
	// -------------------------------------------------
	// Grava o novo WORD através do ponteiro local.
	// -------------------------------------------------
	
	if(!write_local_param_pointer(scope_var->var[var].addr, true, rx)){
	    restore_gen_context(previous_context);
	    return 0;
	}
	
	// Recupera o byte baixo do novo WORD.
	EMIT_CODE(" POPD\r\n");
	
	// -------------------------------------------------
	// Recupera o resultado da expressão.
	// -------------------------------------------------
	
	if(isPostfix){
	    // Descarta o baixo do novo WORD e recupera
	    // os dois bytes do valor original.
	    EMIT_CODE(" POP R2\r\n");
	    EMIT_CODE(" POP R%d\r\n", high_rx);
	}
	
	// Resultado da expressão:
	EMIT_CODE(" STL R%d\r\n", high_rx);
	EMIT_CODE(" PUSHD\r\n");
	EMIT_CODE(" STL R2\r\n");
	
	restore_gen_context(previous_context);
	
	return 1;
}

int gen_incdec_local_vector(bool isWord, bool isPostfix, bool isIncrement, int rx){
    if(!isWord){
        bool preserve_r2 = rx > 2;
        int address_rx = rx == 2 ? rx + 1 : rx;
		
		// O endereço já está preservado em address_rx.
		// Lê o elemento local.
		EMIT_CODE(" SBP\r\n");
		
		// Pós-fixo: preserva o valor original.
		if(isPostfix)
		    EMIT_CODE(" PUSHD\r\n");
		
		// Preserva R2 quando ele pertence ao contexto externo.
		if(preserve_r2)
		    EMIT_CODE(" PUSH R2\r\n");
		
		// Preserva o valor original durante a configuração do IDC.
		EMIT_CODE(" PUSHD\r\n");
			
		// Configura IDC para operar diretamente sobre DR.
		EMIT_CODE(" STD 0x80\r\n");
		EMIT_CODE(" IDC\r\n");
			
		// Recupera o valor original.
		EMIT_CODE(" POPD\r\n");
			
		// Executa o incremento ou decremento.
		if(isIncrement)
			EMIT_CODE(" INCR\r\n");
		else
			EMIT_CODE(" DECR\r\n");
			
		// Preserva o novo valor durante a gravação.
		EMIT_CODE(" PUSHD\r\n");
			
		// R2 recebe o novo valor.
		EMIT_CODE(" LD R2\r\n");
		
		// Recupera o endereço original.
		EMIT_CODE(" STL R%d\r\n", address_rx);
		
		// Grava o novo valor no elemento local.
		EMIT_CODE(" SBW\r\n");
		
		// Recupera o novo valor.
		EMIT_CODE(" POPD\r\n");
		
		if(preserve_r2)
		    EMIT_CODE(" POP R2\r\n");
		
		// Pós-fixo retorna o valor anterior.
		if(isPostfix)
		    EMIT_CODE(" POPD\r\n");
    }else{
        // Precisamos de três registradores:
        // address_rx: endereço do elemento
	    // low_rx:     byte baixo
	    // high_rx:    byte alto
	    //
	    // R2 é reservado para as operações SBW.
	
	    int regs[3];
	    int reg_count = 0;
	
	    for(int r = rx; r <= 7 && reg_count < 3; r++){
	
	        if(r == 2)
	            continue;
	
	        regs[reg_count++] = r;
	    }
	
	    if(reg_count < 3){
	        set_error(ERR_UNEXPECTED_TOKEN);
	        return 0;
	    }
	
	    int address_rx = regs[0];
	    int low_rx     = regs[1];
	    int high_rx    = regs[2];
	
	    bool preserve_r2 = rx > 2;
	
	    if(preserve_r2)
	        EMIT_CODE(" PUSH R2\r\n");
	
	    // ---------------------------------------------
	    // Lê o WORD local.
	    //
	    // O endereço-base aponta para o byte alto.
	    // O endereço + 1 aponta para o byte baixo.
	    //
	    // Resultado:
	    //   byte alto na pilha
	    //   byte baixo em DR
	    // ---------------------------------------------
	
	    EMIT_CODE(" LD R%d\r\n", address_rx);
	
	    // Lê o byte alto.
	    EMIT_CODE(" SBP\r\n");
	    EMIT_CODE(" PUSHD\r\n");
	
	    // Incrementa o endereço para alcançar o byte baixo.
	    rx_idc_config(address_rx);
	    EMIT_CODE(" INCR\r\n");
	    EMIT_CODE(" STL R%d\r\n", address_rx);
	
	    // Lê o byte baixo.
	    EMIT_CODE(" SBP\r\n");
	
	    // Transfere os bytes para os registradores.
	    EMIT_CODE(" LD R%d\r\n", low_rx);
	    EMIT_CODE(" POP R%d\r\n", high_rx);
	
	    // ---------------------------------------------
	    // Preserva o valor original no pós-fixo.
	    // ---------------------------------------------
	
	    if(isPostfix){
	
	        EMIT_CODE(" STL R%d\r\n", high_rx);
	        EMIT_CODE(" PUSHD\r\n");
	
	        EMIT_CODE(" STL R%d\r\n", low_rx);
	        EMIT_CODE(" PUSHD\r\n");
	    }
	
	    // ---------------------------------------------
	    // Incrementa/decrementa o WORD.
	    // ---------------------------------------------
	
	    int idc = (1 << 6) | (high_rx << 3) | low_rx;
	
	    EMIT_CODE(" STD 0x%02X\r\n", idc);
	    EMIT_CODE(" IDC\r\n");
	
	    if(isIncrement)
	        EMIT_CODE(" INCR\r\n");
	    else
	        EMIT_CODE(" DECR\r\n");
	
	    // ---------------------------------------------
	    // Grava o novo WORD.
	    //
	    // Primeiro o byte baixo:
	    // endereço-base + 1.
	    //
	    // Depois o byte alto:
	    // endereço-base.
	    // ---------------------------------------------
	
	    // Grava o byte baixo.
	    EMIT_CODE(" STL R%d\r\n", low_rx);
	    EMIT_CODE(" LD R2\r\n");
	    EMIT_CODE(" STL R%d\r\n", address_rx);
	    EMIT_CODE(" SBW\r\n");
	
	    // Retorna ao endereço do byte alto.
	    rx_idc_config(address_rx);
	    EMIT_CODE(" DECR\r\n");
	
	    // Grava o byte alto.
	    EMIT_CODE(" STL R%d\r\n", high_rx);
	    EMIT_CODE(" LD R2\r\n");
	    EMIT_CODE(" STL R%d\r\n", address_rx);
	    EMIT_CODE(" SBW\r\n");
	
	    // ---------------------------------------------
	    // Recupera o resultado da expressão.
	    // ---------------------------------------------
	
	    if(isPostfix){
	
	        // Recupera o valor antigo.
	        EMIT_CODE(" POP R%d\r\n", low_rx);
	        EMIT_CODE(" POP R%d\r\n", high_rx);
	
	        if(preserve_r2)
	            EMIT_CODE(" POP R2\r\n");
	
	        // Resultado pós-fixo:
	        // alto na pilha e baixo em DR.
	        EMIT_CODE(" STL R%d\r\n", high_rx);
	        EMIT_CODE(" PUSHD\r\n");
	
	        EMIT_CODE(" STL R%d\r\n", low_rx);
	
	    }else{
	
	        if(preserve_r2)
	            EMIT_CODE(" POP R2\r\n");
	
	        // Resultado prefixo:
	        // alto na pilha e baixo em DR.
	        EMIT_CODE(" STL R%d\r\n", high_rx);
	        EMIT_CODE(" PUSHD\r\n");
	
	        EMIT_CODE(" STL R%d\r\n", low_rx);
	    }
    }

    return 1;
}

int gen_incdec_global_vector(bool isWord, bool isPostfix, bool isIncrement, int rx){
    if(!isWord){
		// Lê o elemento usando o endereço já configurado.
        EMIT_CODE(" IN P2\r\n");

        // Preserva o valor original no pós-fixo.
        if(isPostfix)
            EMIT_CODE(" PUSHD\r\n");

        // Configura IDC sem perder o valor em DR.
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" STD 0x80\r\n");
        EMIT_CODE(" IDC\r\n");
        EMIT_CODE(" POPD\r\n");

        if(isIncrement)
            EMIT_CODE(" INCR\r\n");
        else
            EMIT_CODE(" DECR\r\n");

        // Grava no mesmo endereço, sem recalculá-lo.
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" POPD\r\n");
        EMIT_CODE(" OUT P2\r\n");

        // Pós-fixo retorna o valor anterior.
        if(isPostfix)
            EMIT_CODE(" POPD\r\n");
    }else{
		int low_rx = rx == 2 ? rx + 1 : rx;
        int high_rx = rx == 1 ? rx + 2 : rx + 1;

        if(high_rx > 7){
            set_error(ERR_UNEXPECTED_TOKEN);
            return 0;
        }

        // Lê WORD:
        // byte alto na pilha e byte baixo em DR.
        read_global_word();

        EMIT_CODE(" LD R%d\r\n", low_rx);
        EMIT_CODE(" POP R%d\r\n", high_rx);

        // Preserva o valor original no pós-fixo.
        if(isPostfix){
            EMIT_CODE(" STL R%d\r\n", high_rx);
            EMIT_CODE(" PUSHD\r\n");

            EMIT_CODE(" STL R%d\r\n", low_rx);
            EMIT_CODE(" PUSHD\r\n");
        }

        int idc = (1 << 6) | (high_rx << 3) | low_rx;

        EMIT_CODE(" STD 0x%02X\r\n", idc);
        EMIT_CODE(" IDC\r\n");

        if(isIncrement)
            EMIT_CODE(" INCR\r\n");
        else
            EMIT_CODE(" DECR\r\n");

        // Prepara o novo WORD.
        EMIT_CODE(" STL R%d\r\n", high_rx);
        EMIT_CODE(" PUSHD\r\n");

        EMIT_CODE(" STL R%d\r\n", low_rx);
        EMIT_CODE(" PUSHD\r\n");

        write_global_word();

        if(isPostfix){
            EMIT_CODE(" POP R%d\r\n", low_rx);
            EMIT_CODE(" POP R%d\r\n", high_rx);

            EMIT_CODE(" STL R%d\r\n", high_rx);
            EMIT_CODE(" PUSHD\r\n");

            EMIT_CODE(" STL R%d\r\n", low_rx);

        }else{
            EMIT_CODE(" STL R%d\r\n", high_rx);
            EMIT_CODE(" PUSHD\r\n");

            EMIT_CODE(" STL R%d\r\n", low_rx);
        }
    }

    return 1;
}


int gen_incdec_auto_pointer(AST *target, bool isWord, bool isPostfix, bool isIncrement, int rx){
    GenContext previous_context = save_gen_context();

    int low_rx  = rx + 1;
    int high_rx = rx + 2;
    int mask_rx = rx + 3;

    if(mask_rx > 7){
        set_error(ERR_UNEXPECTED_TOKEN);
        restore_gen_context(previous_context);
        return 0;
    }

    // Valida os registradores necessários pelos helpers.
    int local_regs[3];
    int local_reg_count = 0;

    for(int r = low_rx; r <= 7 && local_reg_count < 3; r++){
        if(r != 2)
            local_regs[local_reg_count++] = r;
    }

    int global_high_rx = rx == 1 ? rx + 2 : rx + 1;

    if(isWord && (local_reg_count < 3 || global_high_rx > 7)){
        set_error(ERR_UNEXPECTED_TOKEN);
        restore_gen_context(previous_context);
        return 0;
    }

    // O endereço recebido pelo AUTO é sempre WORD.
    expression_width = WIDTH_WORD;
    pointer_read_width = 2;
    word_decl = true;
    word_attr = true;

    // Calcula o endereço do parâmetro AUTO.
    if(!gen(target->right, false, rx)){
        restore_gen_context(previous_context);
        return 0;
    }

    AutoDispatchLabels dispatch;

    if(!gen_auto_dispatch_begin_stack(low_rx, high_rx, mask_rx, &dispatch)){
        restore_gen_context(previous_context);
        return 0;
    }

    // =================================================
    // CAMINHO LOCAL
    // =================================================

    // Entra no frame da função chamadora.
    enter_caller_frame();

    int address_rx = low_rx == 2 ? low_rx + 1 : low_rx;

    // O helper local utiliza o endereço em address_rx.
    if(address_rx != low_rx){
        EMIT_CODE(" STL R%d\r\n", low_rx);
        EMIT_CODE(" LD R%d\r\n", address_rx);
    }

    EMIT_CODE(" STL R%d\r\n", address_rx);

    // Reutiliza integralmente o incremento/decremento LOCAL.
    if(!gen_incdec_local_vector(isWord, isPostfix, isIncrement, low_rx)){
        leave_caller_frame();
        restore_gen_context(previous_context);
        return 0;
    }

    if(isWord){

        // O helper deixou o byte alto na pilha.
        // Retira-o temporariamente para restaurar o BP.
        EMIT_CODE(" POPD\r\n");

        leave_caller_frame();

        // Recupera o resultado WORD:
        // byte alto na pilha e byte baixo em DR.
        EMIT_CODE(" STL R%d\r\n", local_regs[2]);
        EMIT_CODE(" PUSHD\r\n");
        EMIT_CODE(" STL R%d\r\n", local_regs[1]);

    }else{
        leave_caller_frame();
    }

    gen_auto_dispatch_local_end(dispatch);

    // =================================================
    // CAMINHO GLOBAL
    // =================================================

    // Restaura o endereço global em P0:P1.
    EMIT_CODE(" STL R%d\r\n", low_rx);
    EMIT_CODE(" OUT P1\r\n");

    EMIT_CODE(" STL R%d\r\n", high_rx);
    EMIT_CODE(" OUT P0\r\n");

    // Reutiliza integralmente o incremento/decremento GLOBAL.
    if(!gen_incdec_global_vector(isWord, isPostfix, isIncrement, rx)){
        restore_gen_context(previous_context);
        return 0;
    }

    gen_auto_dispatch_end(dispatch);

    restore_gen_context(previous_context);

    return 1;
}

int gen_incdec_pointer(AST *node, bool is_assign, int rx){

    AST *target = node->left;

    if(!target || target->type != NODE_POINTER || is_assign){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    PointerTargetInfo info;

    if(!resolve_pointer_target(target, &info)){
	    set_error(ERR_UNEXPECTED_TOKEN);
	    return 0;
	}
	
	/*
	bool isGlobalTarget = info.isGlobal || info.isGlobalParam;
	bool isLocalVector = !isGlobalTarget && !info.isParam && info.isLocalAddr;
	bool isLocalParam = info.isParam && !info.isGlobalParam;
	*/
	
	// ________________
	bool isGlobalTarget = info.isGlobal || info.isGlobalParam;
	bool isLocalVector = !isGlobalTarget && !info.isParam && info.isLocalAddr;
	
	/*
	int param_var = -1;
	
	if(target->right && target->right->type == NODE_IDENT && target->right->ident){
	    param_var = find_vars(target->right->ident);
	}
	*/
	int param_var = -1;
	AST *base_ident = find_pointer_base_ident(target->right);
	
	if(base_ident && base_ident->ident)
	    param_var = find_vars(base_ident->ident);
	
	bool isAutoParam = info.isParam && param_var != -1 && scope_var->var[param_var].param_mode == PARAM_SCOPE_AUTO;
	bool isLocalParam = info.isParam && !info.isGlobalParam && !isAutoParam;
    // __________________
    
	if(!isLocalParam && !isGlobalTarget && !isLocalVector && !isAutoParam){
	    set_error(ERR_UNEXPECTED_TOKEN);
	    return 0;
	}

	/*
    int pointee_type = 0;

	if(target->value != TYPE_BYTE && target->value != TYPE_WORD && target->right && target->right->type == NODE_IDENT){
		pointee_type = get_param_pointee_type(target->right->ident);
	}
	*/
	int pointee_type = 0;

	if(target->value != TYPE_BYTE && target->value != TYPE_WORD && base_ident && base_ident->ident)
	    pointee_type = get_param_pointee_type(base_ident->ident);
	
	bool isWord = target->value == TYPE_WORD || (target->value != TYPE_BYTE && pointee_type == TYPE_WORD);
    bool isPostfix = node->value == 0;
    bool isIncrement = node->type == NODE_INC;
	
	if(isAutoParam){
	    return gen_incdec_auto_pointer(target, isWord, isPostfix, isIncrement, rx);	
	}

	if(isLocalParam){
		return (isWord)	? gen_incdec_local_param_word(target, isPostfix, isIncrement, rx)
						: gen_incdec_local_param_byte(target, isPostfix, isIncrement, rx);
	}

    GenContext previous_context = save_gen_context();
    bool previous_force_byte_index = force_byte_index;

    // -------------------------------------------------
    // Identifica o tipo do vetor-base.
    // -------------------------------------------------

    bool base_word = false;
	bool base_is_array = false;
	
	AST *base = target->right;

    while(base && base->type != NODE_IDENT && base->type != NODE_NUM){
        if(base->type == NODE_POINTER || base->type == NODE_ADDRESS)
            base = base->right;
        else
            base = base->left;
    }

    if(base && base->type == NODE_IDENT && base->ident){
	    int var = find_vars(base->ident);
	    if(var != -1){
	        base_word = scope_var->var[var].type == TYPE_WORD;
	        base_is_array = scope_var->var[var].is_array;
	    }
	}
	
	if(isLocalVector && !base_is_array){
	    set_error(ERR_UNEXPECTED_TOKEN);
	    restore_gen_context(previous_context);
	    return 0;
	}

    // -------------------------------------------------
    // Configura o contexto da expressão de endereço.
    // -------------------------------------------------

    if(isLocalVector){
	    expression_width = WIDTH_BYTE;
	    pointer_read_width = 1;
	
	    word_decl = false;
	    word_attr = false;
	
	}else{
	    expression_width = WIDTH_WORD;
	    pointer_read_width = isWord ? 2 : 1;
	
	    word_decl = base_word;
	    word_attr = base_word;
	}

    bool force_word_array_byte_index =
        isWord &&
        target->right &&
        target->right->type == NODE_ADD &&
        target->right->right &&
        target->right->right->type == NODE_SHT_LEFT &&
        target->right->right->left &&
        infer_eval_width(target->right->right->left) == WIDTH_BYTE;

    force_byte_index = previous_force_byte_index || force_word_array_byte_index;

    // Calcula o endereço UMA ÚNICA VEZ.

	int address_rx = rx == 2 ? rx + 1 : rx;

	if(isLocalVector && address_rx > 7){
	    set_error(ERR_UNEXPECTED_TOKEN);
	    restore_gen_context(previous_context);
	    return 0;
	}

    if(!gen(target->right, false, rx)){
        force_byte_index = previous_force_byte_index;
        restore_gen_context(previous_context);
        return 0;
    }

    // Configura P0:P1 com o endereço calculado.
    if(!isLocalVector)
	    write_address_opt();
	else
	    EMIT_CODE(" LD R%d\r\n", address_rx);

    force_byte_index = previous_force_byte_index;

	int success = (isLocalVector) 	?	gen_incdec_local_vector(isWord, isPostfix, isIncrement, rx)
		   							:	gen_incdec_global_vector(isWord, isPostfix, isIncrement, rx);

    restore_gen_context(previous_context);

    return success;
}


int gen_incdec(AST *node, bool is_assign, int rx){

    AST *target = node->left;

    if(!target){
        set_error(ERR_UNEXPECTED_TOKEN);
        return 0;
    }

    // Incremento/decremento de identificadores.
    if(target->type == NODE_IDENT && target->ident){
        return gen_incdec_ident(node, is_assign, rx);
    }

    // Incremento/decremento de elementos indexados.
    if(target->type == NODE_POINTER){
        return gen_incdec_pointer(node, is_assign, rx);
    }

    set_error(ERR_UNEXPECTED_TOKEN);
    return 0;
}


int gen(AST *node, bool is_assign, int rx) {
	if(!node) return 0;
	
    switch (node->type) {
        case NODE_NUM:		 {
        	gen_move(node, LOW_PART, LITERAL, 0);
			return 1;
		}
        case NODE_ADD:		 {
        	gen_math(node, is_assign, rx, NODE_ADD);
			return 2;
		}
        case NODE_SUB:		 {
        	gen_math(node, is_assign, rx, NODE_SUB);
			return 3;
		}
        case NODE_MUL:		 {
        	gen_math(node, is_assign, rx, NODE_MUL);
			return 1;
		}
        case NODE_DIV:		 {
        	if(expression_width == WIDTH_WORD){
		        gen_math(node, is_assign, rx, NODE_DIV);
		        return 1;
		    }
					
        	EMIT_CODE(" PUSH R0\r\n");
        	gen_math(node, is_assign, rx, NODE_DIV);
        	EMIT_CODE(" POP R0\r\n");
			return 1;
		}
		case NODE_MOD: 		 {
			if(expression_width == WIDTH_WORD){
		        gen_math(node, is_assign, rx, NODE_MOD);
		        return 1;
		    }
		    
			gen_math(node, is_assign, rx, NODE_DIV);
			gen_move(node, 0, REGISTER, R0);
			return 1;
		}
		case NODE_AND_BIT: 	 {
			gen_math(node, is_assign, rx, NODE_AND_BIT);
			return 1;
		}
		case NODE_OR_BIT: 	 {
			gen_math(node, is_assign, rx, NODE_OR_BIT);
			return 1;
		}
		case NODE_XOR_BIT: 	 {
			gen_math(node, is_assign, rx, NODE_XOR_BIT);
			return 1;
		}
		case NODE_NOT_BIT: 	 {
			gen_math(node, is_assign, rx, NODE_NOT_BIT);
			return 1;
		}
		case NODE_SHT_LEFT:  {
			gen_shift(node, is_assign, rx, NODE_SHT_LEFT);
			return 1;
		}
        case NODE_SHT_RIGHT: {
        	gen_shift(node, is_assign, rx, NODE_SHT_RIGHT);
			return 1;
		}
		case NODE_OR: 	 	 {
			gen_logic(node, is_assign, rx, NODE_OR_BIT);
			return 1;
		}
        case NODE_AND: 	 	 {
        	gen_logic(node, is_assign, rx, NODE_AND_BIT);
			return 1;
		}
		case NODE_NOT: 		 {
			gen_logic(node, is_assign, rx, NODE_NOT);
			return 1;
		}
		case NODE_EXP: 		 {
			gen_math_exp(node, is_assign, rx);
			return 1;
		}
        case NODE_EQUAL: 	 {
        	gen_relational(node, is_assign, rx, NODE_EQUAL, cond_state);
			return 1;
		}
        case NODE_DIFF:  	 {
        	gen_relational(node, is_assign, rx, NODE_DIFF, cond_state);
			return 1;
		}
        case NODE_LESS:  	 {
        	gen_relational(node, is_assign, rx, NODE_LESS, cond_state);
			return 1;
		}
        case NODE_GREAT:   	 {
        	gen_relational(node, is_assign, rx, NODE_GREAT, cond_state);
			return 1;
		}
        case NODE_LESS_EQ: 	 {
        	gen_relational(node, is_assign, rx, NODE_LESS_EQ, cond_state);
			return 1;
		}
        case NODE_GREAT_EQ:  {
        	gen_relational(node, is_assign, rx, NODE_GREAT_EQ, cond_state);
			return 1;
		}
        case NODE_ASSIGN: 	 {
        	return gen_io_write(node, false, rx);
		}
        case NODE_IDENT:	 {
        	return gen_io_read(node, is_assign);
		}
		case NODE_POINTER:	 {
			return gen_io_pointer(node, is_assign, rx);
		}
		case NODE_ADDRESS:	 {
			return gen_io_address(node, is_assign, rx);
		}
		case NODE_CALL: {
		    return gen_functions_call(node, is_assign, rx);
		}
		case NODE_STRING:	{
			return gen_string(node);
		}
		case NODE_NEG:		{
			return gen_negative(node, is_assign, rx);
		}
        case NODE_INC:
        case NODE_DEC: {
            return gen_incdec(node, is_assign, rx);
        }
    }
    return 1;
}

const char *get_function_address_label(AST *node){

    if(!node ||
       node->type != NODE_ADDRESS ||
       !node->right ||
       node->right->type != NODE_IDENT ||
       !node->right->ident)
        return NULL;

    // Variáveis têm prioridade sobre funções.
    if(find_vars(node->right->ident) != -1)
        return NULL;

    if(find_function(node->right->ident) == -1)
        return NULL;

    return node->right->ident;
}

int gen_stmt(Stmt *s) {
	if(!s) return 0;
	
	bool st=true;
	
	while(s) {
	    switch(s->type) {
		    case STMT_EXPR: {
		    	word_decl = false;
		    	word_attr = false;	// NEW
				pointer_read_width = 1;
				expression_width = WIDTH_BYTE;
				//pointer_read_width = 1;
				//expression_width = infer_eval_width(s->expr);
				//infer_pointer_reads(s->expr, expression_width);
        
		    	// Optimization Point
				// ----------------------------------------------------- 
				if(!optimizer(s->expr, false)){
					return 0;
				}
				// -----------------------------------------------------
				
				if(s->expr->type == NODE_INC || s->expr->type == NODE_DEC){
				    if(infer_node_width(s->expr) == WIDTH_WORD)
				        EMIT_CODE(" POPD\r\n");
				}
		        break;
		    }
		
			case STMT_IF: {
			    int lbl_else = label_count++;
			    int lbl_end  = s->else_branch ? label_count++ : lbl_else;
			    word_attr = false;
				word_decl = false;

				pointer_read_width = 1;
				expression_width = infer_eval_width(s->expr);
				infer_pointer_reads(s->expr, expression_width);
				
				// Optimization Point
				// ----------------------------------------------------- 
				if(!optimizer(s->expr, false))	return 0;
				// -----------------------------------------------------
			    
			    if(s->expr->type != NODE_AND && s->expr->type != NODE_OR)
					gen_word_state(s->expr->type);
			
			    if (s->else_branch) {
			        EMIT_CODE(" JZ else_%d\r\n", lbl_else);
			        enter_scope(GENERATOR, STMT_IF);
			        if(!gen_stmt(s->then_branch)) return 0;
			        if(current_scope->allocs){
		    			EMIT_CODE(" STD %d\r\n SSP\r\n", -current_scope->allocs);
		    			current_scope->allocs = 0;
					}
			        leave_scope();
			        EMIT_CODE(" JP endif_%d\r\n", lbl_end);
			        EMIT_CODE("else_%d:\r\n", lbl_else);
			        enter_scope(GENERATOR, STMT_IF);
			        if(!gen_stmt(s->else_branch)) return 0;
			        if(current_scope->allocs){
		    			EMIT_CODE(" STD %d\r\n SSP\r\n", -current_scope->allocs);
		    			current_scope->allocs = 0;
					}
			        leave_scope();
			        EMIT_CODE("endif_%d:\r\n", lbl_end);
			    } else {
			        EMIT_CODE(" JZ endif_%d\r\n", lbl_else);
			        enter_scope(GENERATOR, STMT_IF);
			        if(!gen_stmt(s->then_branch)) return 0;
			        if(current_scope->allocs){
		    			EMIT_CODE(" STD %d\r\n SSP\r\n", -current_scope->allocs);
		    			current_scope->allocs = 0;
					}
			        leave_scope();
			        EMIT_CODE("endif_%d:\r\n", lbl_else);
			    }
			    break;
			}

		    case STMT_WHILE: {
			    int lbl_begin = label_count++;
			    int lbl_end   = label_count++;
			    
			    word_attr = false;
				word_decl = false;
				pointer_read_width = 1;
				expression_width = infer_eval_width(s->expr);
				infer_pointer_reads(s->expr, expression_width);	
				
			    // salvar contexto anterior (para loops aninhados)
			    int old_begin = loop_begin_label;
			    int old_end   = loop_end_label;
			
			    loop_begin_label = lbl_begin;
			    loop_end_label   = lbl_end;
			    word_decl = false;
			
			    EMIT_CODE("while_begin_%d:\r\n", lbl_begin);
			
				// Optimization Point
				// ----------------------------------------------------- 
				if(s->expr){
					if(!optimizer(s->expr, false))	return 0;
					
					if(s->expr->type != NODE_AND && s->expr->type != NODE_OR)
						gen_word_state(s->expr->type);
					
					EMIT_CODE(" JZ while_end_%d\r\n", lbl_end);
				}
				// -----------------------------------------------------
			    //gen(s->expr, &st, 0);
			
				enter_scope(GENERATOR, STMT_WHILE);
			    if (s->body)
			        if(!gen_stmt(s->body)) return 0;
			    if(current_scope->allocs){
		    		EMIT_CODE(" STD %d\r\n SSP\r\n", -current_scope->allocs);
		    		current_scope->allocs = 0;
				}
			    leave_scope();
			
			    EMIT_CODE(" JP while_begin_%d\r\n", lbl_begin);
			    EMIT_CODE("while_end_%d:\r\n", lbl_end);
			
			    // restaurar contexto
			    loop_begin_label = old_begin;
			    loop_end_label   = old_end;
			
			    break;
			}

			
			case STMT_BREAK:{
				gen_stack_regularization();
			    EMIT_CODE(" JP while_end_%d\r\n", loop_end_label);
			    break;
			}
			
			case STMT_CONTINUE:{
				gen_stack_regularization();
			    EMIT_CODE(" JP while_begin_%d\r\n", loop_begin_label);
			    break;
			}
			
			case STMT_DECL: {
			
			    pointer_read_width = 1;
			    expression_width = WIDTH_BYTE;
			
			    word_attr = false;
			    word_decl = false;
			
			    int var_index = find_vars(s->ident);
			
			    if(var_index == -1)
			        return 0;
			
			    Symbol *symbol = &scope_var->var[var_index];
			    int total_size = s->array_size * s->vtype;
			    bool is_global = symbol->scope == GLOBAL;
			
			    NodeType type = (s->expr) ? s->expr->type : NODE_NUM;
			    int eval_result = 0;
			    bool st = true;
			
			    // -------------------------------------------------
			    // VETORES GLOBAIS
			    // -------------------------------------------------
			
			    
				if(is_global && s->is_array) {

				    // Valores numéricos e endereços de funções.
				    int *values = calloc(s->array_size, sizeof(int));
				    const char **labels = calloc(s->array_size, sizeof(char*));
				
				    if(!values || !labels) {
				        free(values);
				        free(labels);
				        return 0;
				    }
				
				    // Primeiro valida todos os elementos.
				    for(int i = 0; i < s->array_count; i++) {
				
				        AST *value = s->array_values[i];
				
				        if(!value) {
				            free(values);
				            free(labels);
				            set_error(ERR_UNEXPECTED_TOKEN);
				            return 0;
				        }
				
				        // Verifica se é um endereço de função.
				        const char *label = get_function_address_label(value);
				
				        if(label) {
				
				            // Endereços de funções ocupam WORD.
				            if(s->vtype != TYPE_WORD) {
				                free(values);
				                free(labels);
				                set_error(ERR_UNEXPECTED_TOKEN);
				                return 0;
				            }
				
				            labels[i] = label;
				            continue;
				        }
				
				        if(value->type == NODE_STRING) {
				            free(values);
				            free(labels);
				            set_error(ERR_UNEXPECTED_TOKEN);
				            return 0;
				        }
				
				        // Expressões constantes continuam funcionando normalmente.
				        bool valid = true;
				
				        values[i] = eval(value, &valid);
				
				        if(!valid) {
				            free(values);
				            free(labels);
				            set_error(ERR_UNEXPECTED_TOKEN);
				            return 0;
				        }
				    }
				
				    // Gera a declaração de dados.
				    char *directive =
				        (s->vtype == TYPE_BYTE) ? "DB" : "DW";
				
				    EMIT_DATA("%s:\r\n %s ", s->ident, directive);
				
				    for(int i = 0; i < s->array_size; i++) {
				
				        if(i > 0)
				            EMIT_DATA(", ");
				
				        // Endereço de função: utiliza o próprio rótulo.
				        if(labels[i]) {
				            EMIT_DATA("%s", labels[i]);
				        }
				        else if(s->vtype == TYPE_BYTE) {
				            EMIT_DATA("%d", values[i]);
				        }
				        else {
				            EMIT_DATA("0x%04X", values[i] & 0xFFFF);
				        }
				    }
				
				    EMIT_DATA("\r\n");
				
				    free(values);
				    free(labels);
				}

			
			    // -------------------------------------------------
			    // VARIÁVEIS GLOBAIS NORMAIS
			    // -------------------------------------------------
			
			    else if(is_global) {
			
			        if(s->expr)
			            eval_result = eval(s->expr, &st);
			
			        if(!st)
			            eval_result = 0;
			
			        if(type != NODE_STRING) {
			
			            char *vtype = (s->vtype == TYPE_BYTE) ? "DB" : "DW";
			            EMIT_DATA("%s:\r\n %s %d\r\n", s->ident, vtype, eval_result);
			
						// Inicialização em tempo de execução.
						if(s->expr && !st) {
						
						    AST assign_node = {0};
						
						    assign_node.type = NODE_ASSIGN;
						    assign_node.left = new_ident(s->ident);
						    assign_node.right = s->expr;
						
						    if(!gen(&assign_node, false, 0))
						        return 0;
						}
					
			        }else{
			            EMIT_DATA("%s:\r\n DB \"%s\",0\r\n", s->ident, s->expr->ident);
			        }
			    }
			
			    // -------------------------------------------------
			    // VARIÁVEIS LOCAIS
			    // -------------------------------------------------
			
			    else if(symbol->scope == LOCAL) {
			
			        has_ssp = true;
					
					if(s->is_array) {
					
					    // Reserva o espaço completo do vetor.
					    EMIT_CODE(" STD %d\r\n SSP\r\n", total_size);
					
					    current_scope->allocs += total_size;
					
					    // Inicializa os elementos diretamente na pilha.
					    if(s->array_count > 0) {
					
					        for(int i = 0; i < s->array_size; i++) {
					
					            if(s->vtype == TYPE_BYTE) {
					
					                // ---------------------------------
					                // Inicialização BYTE (mantida)
					                // ---------------------------------
					
					                if(i < s->array_count) {
					
					                    if(!gen(s->array_values[i], false, 0))
					                        return 0;
					
					                } else {
					                    EMIT_CODE(" STD 0\r\n");
					                }
					
					                write_local_byte(symbol->addr + i + 1);
					
					            } else {
					
					                // ---------------------------------
					                // Inicialização WORD
					                // ---------------------------------
					
					                ExprWidth previous_width = expression_width;
					                bool previous_word_decl = word_decl;
					                bool previous_word_attr = word_attr;
					
					                expression_width = WIDTH_WORD;
					                word_decl = true;
					                word_attr = false;
					
					                if(i < s->array_count) {
					
					                    AST *value = s->array_values[i];
					
					                    if(!gen(value, false, 0))
					                        return 0;
					
					                    // BYTE precisa ser estendido para WORD.
					                    if(infer_node_width(value) == WIDTH_BYTE)
					                        gen_zero_extend_word(ctx.RX);
					
					                } else {
					
					                    // Elemento não inicializado = 0x0000.
					                    EMIT_CODE(" STD 0\r\n");
					                    gen_zero_extend_word(ctx.RX);
					                }
					
					                // Cada elemento WORD ocupa dois offsets.
					                write_local_word(symbol->addr + (i * 2) + 1);
					
					                expression_width = previous_width;
					                word_decl = previous_word_decl;
					                word_attr = previous_word_attr;
					            }
					        }
					    }
					}

					else if(type != NODE_STRING) {
			
			            EMIT_CODE(" STD %d\r\n SSP\r\n", s->vtype);
			            current_scope->allocs += s->vtype;
						
						// Inicialização das variáveis locais normais.
				        if(s->expr) {
				
				            AST assign_node = {0};
				
				            assign_node.type = NODE_ASSIGN;
				            assign_node.left = new_ident(s->ident);
				            assign_node.right = s->expr;
				
				            if(!gen(&assign_node, false, 0))
				                return 0;
				        }
			        
			        }else{
			
			            int size_str = strlen(s->expr->ident);
			
			            EMIT_CODE(" STD %d\r\n SSP\r\n", size_str + 1);
			
			            int i = 0;
			
			            for(; i < size_str; i++) {
			                EMIT_CODE(" STD '%c'\r\n LD R2\r\n", s->expr->ident[i]);
			                EMIT_CODE(" STD %d\r\n SBW\r\n", i + 1);
			            }
			
			            EMIT_CODE(" CDR\r\n LD R2\r\n");
			            EMIT_CODE(" STD %d\r\n SBW\r\n", i + 1);
			
			            current_scope->allocs += size_str + 1;
			        }
			    }
			
			    break;
			}

			
			case STMT_FUNCTION: {
				/*
				bool previous_has_ssp = has_ssp;
				has_ssp = false;

				pointer_read_width = 1;
				expression_width = WIDTH_BYTE;
				
				word_decl = false;
				func_decl = true;
				function = s->func_name;
				*/

			    // Salva o contexto externo.
			    GenContext previous_context = save_gen_context();
			
			    bool previous_has_ssp = has_ssp;
			    bool previous_func_decl = func_decl;
			    char *previous_function = function;
			
			    // Inicializa um contexto independente para a função.
			    has_ssp = false;
			
			    word_decl = false;
			    word_attr = false;
			    is_param = false;
			
			    pointer_read_width = 1;
			    expression_width = WIDTH_BYTE;
			
			    ctx.RX = 0;
			
			    func_decl = true;
			    function = s->func_name;
			    
				EMIT_CODE("\r\n%s:\r\n", function);
    			EMIT_CODE(" PUSHB\r\n PUSHS\r\n POPB\r\n\r\n");
    			EMIT_CODE(" PUSH R0\r\n\r\n");
    			
    			enter_scope(GENERATOR, STMT_FUNCTION);
				//if(!gen_stmt(s->func_body)) return 0;
				/*
    			if(!gen_stmt(s->func_body)) {
					has_ssp = previous_has_ssp;
					return 0;
				}
				*/
				if(!gen_stmt(s->func_body)) {

				    restore_gen_context(previous_context);
				
				    has_ssp = previous_has_ssp;
				    func_decl = previous_func_decl;
				    function = previous_function;
				
				    return 0;
				}
				
    			int func_idx = find_function(function);
    			int func_type = functab[func_idx].ret_type;
    			
    			EMIT_CODE("\r\n__%s_end:\r\n", function);
    			if(current_scope->allocs){
    				EMIT_CODE(" LD R0\r\n");
    				if(func_type == TYPE_WORD)
    					EMIT_CODE(" STD 4\r\n SBW\r\n");
		    		EMIT_CODE(" STD %d\r\n SSP\r\n", -current_scope->allocs);
		    		EMIT_CODE(" STL R0\r\n");
		    		current_scope->allocs = 0;
				}else if(func_type == TYPE_WORD){
					EMIT_CODE(" LD R0\r\n");
					EMIT_CODE(" STD 4\r\n SBW\r\n");
					EMIT_CODE(" STL R0\r\n");
				}
    			EMIT_CODE("\r\n POP R0\r\n");
    			
				if(has_ssp) 
					EMIT_CODE("\r\n PUSHB\r\n POPS");
    			EMIT_CODE("\r\n POPB\r\n");
    			EMIT_CODE(" RET\r\n");
    			
				leave_scope();
				
				/*
				has_ssp = previous_has_ssp;
    			function = NULL;
    			func_decl = false;
    			*/
    			
    			// Restaura integralmente o contexto anterior.
				restore_gen_context(previous_context);
				
				has_ssp = previous_has_ssp;
				function = previous_function;
				func_decl = previous_func_decl;

				break;
			}
			
			case STMT_RETURN: {
				word_attr = false;
				word_decl = false;
				is_param = false;
				pointer_read_width = 1;
				int idx = find_function(function);
				expression_width = (functab[idx].ret_type == TYPE_WORD) ? WIDTH_WORD : WIDTH_BYTE;

				//expression_width = infer_eval_width(s->expr);
				//infer_pointer_reads(s->expr, expression_width);
				word_decl = false;
				
				if(s->expr){
					int result = eval(s->expr, &st);
					
					if(st && function){
						int idx = find_function(function);
						if(functab[idx].ret_type == TYPE_WORD){
							EMIT_CODE(" STD %d::8\r\n", result);
							EMIT_CODE(" LD R2\r\n");
						}
						if(result > 255)
							EMIT_CODE(" STD %d::0\r\n", result);
						else
							EMIT_CODE(" STD %d\r\n", result);
					}else{
						if(!gen(s->expr, false, 0)) return 0;
						if(functab[idx].ret_type == TYPE_WORD)
							EMIT_CODE(" POP R2\r\n");	
					}
				}
				
				if(function)		
					EMIT_CODE(" JP __%s_end\r\n", function);
				else{
					EMIT_CODE("\r\n POPB\r\n");
    				EMIT_CODE(" RET\r\n");
				}
				break;
			}
			
			case STMT_ASM: {
           		if(s->expr)
           			EMIT_CODE(" %s\r\n", s->expr->ident);
				break;
			}

	    }
	
	    s = s->next;
	}
    return 1;
}


void wrx_parser(Stmt **head){
    Stmt **curr = head;

	global_scope = create_scope();
	current_scope = global_scope;
	
    while (peek()->type != TOK_EOF) {

        // ---- Função global?
        if ((peek()->type == TOK_BYTE || peek()->type == TOK_WORD) &&
            tokens[tok_pos + 1].type == TOK_IDENT &&
            tokens[tok_pos + 2].type == TOK_LPAREN)
        {
            *curr = parse_function();
        }
        else
        {
        	
            *curr = parse_statement();
        }

        if (*curr == NULL)
            return;
            
        while ((*curr)->next)
            curr = &((*curr)->next);

        curr = &((*curr)->next);
    }

    current_scope->childs = 0;
}

/*
int wrx_builder(Stmt* parsing){
	return gen_stmt(parsing);
}
*/
int wrx_builder(Stmt* parsing){
    int result = gen_stmt(parsing);

    if(!result){
        if(error_code != ERR_NONE)
            get_error();

        return 0;
    }

    return 1;
}

void append_buffer(char **dest, const char *src)
{
    if (!src) return;

    size_t dest_len = (*dest) ? strlen(*dest) : 0;
    size_t src_len  = strlen(src);

    char *new_buf = realloc(*dest, dest_len + src_len + 1);
    if (!new_buf) {
        fprintf(stderr, "Erro de memória\r\n");
        exit(1);
    }

    memcpy(new_buf + dest_len, src, src_len + 1); // copia com '\0'
    *dest = new_buf;
}

void build_buffer(void)
{
    final_buf = NULL;
    
    if(div_word_used)
        emit_div_word_routine();
        
    if(data_buf){
    	append_buffer(&final_buf, " JP __main\r\n\r\n");
		append_buffer(&final_buf, data_buf);	
	}
	
	append_buffer(&final_buf, "\r\n__main:\r\n");
    append_buffer(&final_buf, " PUSHB\r\n PUSHS\r\n POPB\r\n\r\n");
    append_buffer(&final_buf, " PUSH R0\r\n");
    if(code_buf)
    	append_buffer(&final_buf, code_buf);
    append_buffer(&final_buf, " JP __end\r\n");
    
    if(func_buf)
    	append_buffer(&final_buf, func_buf);
    append_buffer(&final_buf, "\r\n__end:\r\n");
}


typedef enum {
	_DATA,
	_CODE,
	_FUNC,
	_FULL
}SectionType;

char* compile(char *source) {

	has_ssp = false;
	unsigned char *mach = NULL;
	Stmt *syntax = NULL;    
    error_code = ERR_NONE;
	error_line = 0;

	wrx_lexer(source);
    if(get_error()) return NULL;

    wrx_parser(&syntax);
	if(get_error()) return NULL;
	
    if(!wrx_builder(syntax)) return NULL;
    if(get_error()) return NULL;
	
    build_buffer();
    
    if(!assemble_buffer(final_buf, &mach, false))
    	mach = NULL;
    
    return (char*)mach;
}

void show_asm(SectionType section){
	switch(section){
		case _DATA: printf("%s\n", data_buf ? data_buf : "");
					break;
		case _CODE:	printf("%s\n", code_buf ? code_buf : "");
					break;
		case _FUNC:	printf("%s\n", func_buf ? func_buf : "");
					break;
		case _FULL:	printf("%s\n", final_buf ? final_buf : "");
					break;
	}
}


void free_ast(AST *node) {
    if (node == NULL)
        return;

    free_ast(node->left);
    free_ast(node->right);

    if (node->type == NODE_IDENT && node->ident != NULL) {
        free(node->ident);
    }

    free(node);
}


/* =====================================================================
* FUNÇÕES E ESTRUTURAS DO PRÉ-COMPILADOR
* ====================================================================== 
*/

typedef enum {
    DIRECTIVE_INCLUDE,
    DIRECTIVE_DEFINE
} DirectiveType;

typedef struct {
    DirectiveType type;
    const char *name;
} Directive;

typedef struct {
    char *data;
    size_t size;
    size_t capacity;
} StringBuffer;


static int buffer_init(StringBuffer *buffer, size_t capacity)
{
    buffer->data = malloc(capacity);

    if (!buffer->data)
        return 0;

    buffer->size = 0;
    buffer->capacity = capacity;

    buffer->data[0] = '\0';

    return 1;
}

static int buffer_reserve(StringBuffer *buffer, size_t extra)
{
    size_t required = buffer->size + extra + 1;

    if (required <= buffer->capacity)
        return 1;

    size_t new_capacity = buffer->capacity;

    while (new_capacity < required)
        new_capacity *= 2;

    char *new_data = realloc(buffer->data, new_capacity);

    if (!new_data)
        return 0;

    buffer->data = new_data;
    buffer->capacity = new_capacity;

    return 1;
}

static int buffer_append(StringBuffer *buffer, const char *data, size_t size) {
    if (!buffer_reserve(buffer, size))
        return 0;

    memcpy(buffer->data + buffer->size, data, size);

    buffer->size += size;
    buffer->data[buffer->size] = '\0';

    return 1;
}

static const char *skip_spaces2(const char *ptr)
{
    while (*ptr && isspace((unsigned char)*ptr))
        ptr++;

    return ptr;
}


/*
 PARSER DE INCLUDE E PRÉ-COMPILADOR
 * Retorna:
 *
 *   1 = include encontrado
 *   0 = não é include
 *  -1 = include inválido
 */
static int parse_include(const char *line, char **filename, size_t *directive_size){
    const char *ptr = line;

    ptr = skip_spaces2(ptr);
    if (strncmp(ptr, "include", 7) != 0)	return 0;
    ptr += 7;

    if (*ptr && !isspace((unsigned char)*ptr) && *ptr != '"')	return 0;
    ptr = skip_spaces2(ptr);
    if (*ptr != '"')	return -1;
    ptr++;

    const char *start = ptr;
    while (*ptr && *ptr != '"')	ptr++;
    if (*ptr != '"')	return -1;

    size_t length = ptr - start;

    char *name = malloc(length + 1);
    if (!name)	return -1;

    memcpy(name, start, length);
    name[length] = '\0';
    ptr++;
    ptr = skip_spaces2(ptr);

    if (*ptr != '\0' && *ptr != '\n' && *ptr != '\r') {
        free(name);
        return -1;
    }
    *filename = name;

    return 1;
}

int precompile(char **source, long *size) {
    if (!source || !*source)	return 0;

    const char *input = *source;
    StringBuffer output;
    size_t initial_capacity = (*size > 0) ? (size_t)*size + 1 : strlen(input) + 1;

    if (initial_capacity < 64)	initial_capacity = 64;
    if (!buffer_init(&output, initial_capacity))	return 0;

    const char *ptr = input;

    while (*ptr) {
        const char *line_start = ptr;
        const char *line_end = strchr(ptr, '\n');
        size_t line_length = (line_end) ? (size_t)(line_end - line_start) : strlen(line_start);

        char *line = malloc(line_length + 1);
        if (!line) {
            free(output.data);
            return 0;
        }

        memcpy(line, line_start, line_length);
        line[line_length] = '\0';
        char *filename = NULL;

        int result = parse_include(line, &filename, NULL);
        free(line);
        
        if (result == 0) {
            if (!buffer_append(&output, line_start, line_length)) {
                free(output.data);
                return 0;
            }
        } else if (result == -1) {
            fprintf(stderr, "Erro: diretiva #include invalida.\n");
            free(output.data);
            return 0;
        } else {
            long included_size = 0;
            char *included = load_file_to_buffer(filename, &included_size);

            if (!included) {
                fprintf(stderr, "Erro: nao foi possivel incluir '%s'.\n", filename);
                free(filename);
                free(output.data);
                return 0;
            }

            if (!buffer_append(&output, included, (size_t)included_size)) {
                free(included);
                free(filename);
                free(output.data);
                return 0;
            }

            free(included);
            free(filename);
        }

        if (line_end) {
            if (!buffer_append(&output, "\n", 1)) {
                free(output.data);
                return 0;
            }
            ptr = line_end + 1;
        } else {
            ptr = line_start + line_length;
        }
    }

    free(*source);
    *source = output.data;
    if (size)	*size = (long)output.size;

    return 1;
}


#endif
