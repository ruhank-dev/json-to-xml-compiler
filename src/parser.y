%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

extern int yylex(void);
extern int yylineno;
extern int yycolumn;

// the root of the finished AST, read by main after parsing
Node *parse_result = NULL;

void yyerror(const char *msg) {
    fprintf(stderr, "Error: %s at line %d, col %d\n", msg, yylineno, yycolumn);
    exit(1);
}
%}

%union {
    char *str;
    Node *node;
}

%token LBRACE RBRACE LBRACKET RBRACKET COLON COMMA TOK_NULL
%token <str> STRING NUMBER TOK_TRUE TOK_FALSE
%type  <node> val obj arr members member items

%%

// top level: one JSON value
input : val { parse_result = $1; } ;

// any JSON value
val
    : obj               { $$ = $1; }
    | arr               { $$ = $1; }
    | STRING            { $$ = mk_str($1);  free($1); }
    | NUMBER            { $$ = mk_num($1);  free($1); }
    | TOK_TRUE          { $$ = mk_bool($1); free($1); }
    | TOK_FALSE         { $$ = mk_bool($1); free($1); }
    | TOK_NULL          { $$ = mk_null(); }
    ;

// JSON object
obj
    : LBRACE RBRACE          { $$ = mk_obj(); }
    | LBRACE members RBRACE  { $$ = $2; }
    ;

// one or more key-value pairs
members
    : member                 { Node *o = mk_obj(); add_kid(o, $1); $$ = o; }
    | members COMMA member   { add_kid($1, $3); $$ = $1; }
    ;

// a single key-value pair
member
    : STRING COLON val       { $$ = mk_pair($1, $3); free($1); }
    ;

// JSON array
arr
    : LBRACKET RBRACKET        { $$ = mk_arr(); }
    | LBRACKET items RBRACKET  { $$ = $2; }
    ;

// one or more array elements
items
    : val                  { Node *a = mk_arr(); add_kid(a, $1); $$ = a; }
    | items COMMA val      { add_kid($1, $3); $$ = $1; }
    ;

%%
