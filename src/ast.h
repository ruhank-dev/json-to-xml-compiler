#ifndef AST_H
#define AST_H

// all possible node types in the AST
typedef enum {
    OBJ, ARR, STR, NUM, BOL, NUL, PAIR
} Kind;

typedef struct Node Node;

// linked list to hold children of a node
typedef struct Kids {
    Node        *node;
    struct Kids *next;
} Kids;

// a single node in the AST
struct Node {
    Kind  kind;
    char *val;
    char *key;
    Kids *kids;
};

Node *mk_obj(void);
Node *mk_arr(void);
Node *mk_str(const char *v);
Node *mk_num(const char *v);
Node *mk_bool(const char *v);
Node *mk_null(void);
Node *mk_pair(const char *k, Node *v);
void  add_kid(Node *parent, Node *child);
void  print_ast(Node *n, int depth);
void  to_xml(Node *n, int depth);
void  free_node(Node *n);

#endif
