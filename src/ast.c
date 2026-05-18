#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

// copy a string safely
static char *dup(const char *s) {
    if (!s) return NULL;
    char *d = strdup(s);
    if (!d) { fprintf(stderr, "Error: out of memory\n"); exit(1); }
    return d;
}

// allocate a blank node of given kind
static Node *mk(Kind k) {
    Node *n = calloc(1, sizeof(Node));
    if (!n) { fprintf(stderr, "Error: out of memory\n"); exit(1); }
    n->kind = k;
    return n;
}

// append a child node to the end of a parent's kids list
void add_kid(Node *p, Node *c) {
    Kids *cell = malloc(sizeof(Kids));
    if (!cell) { fprintf(stderr, "Error: out of memory\n"); exit(1); }
    cell->node = c;
    cell->next = NULL;
    if (!p->kids) {
        p->kids = cell;
    } else {
        Kids *cur = p->kids;
        while (cur->next) cur = cur->next;
        cur->next = cell;
    }
}

Node *mk_obj(void)             { return mk(OBJ); }
Node *mk_arr(void)             { return mk(ARR); }
Node *mk_null(void)            { return mk(NUL); }
Node *mk_str(const char *v)    { Node *n = mk(STR); n->val = dup(v); return n; }
Node *mk_num(const char *v)    { Node *n = mk(NUM); n->val = dup(v); return n; }
Node *mk_bool(const char *v)   { Node *n = mk(BOL); n->val = dup(v); return n; }

// pair node holds the key and the value node as its child
Node *mk_pair(const char *k, Node *v) {
    Node *n = mk(PAIR);
    n->key = dup(k);
    add_kid(n, v);
    return n;
}

// return a readable name for each node kind
static const char *kind_name(Kind k) {
    switch (k) {
        case OBJ:  return "OBJECT";
        case ARR:  return "ARRAY";
        case STR:  return "STRING";
        case NUM:  return "NUMBER";
        case BOL:  return "BOOL";
        case NUL:  return "NULL";
        case PAIR: return "PAIR";
    }
    return "?";
}

// print the AST tree to stderr for debugging
void print_ast(Node *n, int d) {
    if (!n) return;
    for (int i = 0; i < d; i++) printf("  ");
    printf("[%s]", kind_name(n->kind));
    if (n->key) printf(" key=\"%s\"", n->key);
    if (n->val) printf(" value=\"%s\"", n->val);
    printf("\n");
    for (Kids *k = n->kids; k; k = k->next)
        print_ast(k->node, d + 1);
}

// escape special XML characters in text
static void esc(const char *s) {
    for (; *s; s++) {
        switch (*s) {
            case '&':  printf("&amp;");  break;
            case '<':  printf("&lt;");   break;
            case '>':  printf("&gt;");   break;
            case '"':  printf("&quot;"); break;
            case '\'': printf("&apos;"); break;
            default:   putchar(*s);      break;
        }
    }
}

static void indent(int d) {
    for (int i = 0; i < d; i++) printf("  ");
}

// recursively convert a node to XML under a given tag name
static void xml_inner(Node *n, const char *tag, int d) {
    if (!n) return;
    switch (n->kind) {
        case STR:
        case NUM:
        case BOL:
            indent(d);
            if (tag) printf("<%s>", tag);
            esc(n->val ? n->val : "");
            if (tag) printf("</%s>", tag);
            printf("\n");
            break;
        case NUL:
            indent(d);
            if (tag) printf("<%s/>", tag);
            printf("\n");
            break;
        case OBJ:
            if (tag) { indent(d); printf("<%s>\n", tag); }
            for (Kids *k = n->kids; k; k = k->next)
                xml_inner(k->node, NULL, tag ? d + 1 : d);
            if (tag) { indent(d); printf("</%s>\n", tag); }
            break;
        case PAIR:
            if (n->kids) xml_inner(n->kids->node, n->key, d);
            break;
        case ARR:
            if (tag) { indent(d); printf("<%s>\n", tag); }
            for (Kids *k = n->kids; k; k = k->next)
                xml_inner(k->node, "item", tag ? d + 1 : d);
            if (tag) { indent(d); printf("</%s>\n", tag); }
            break;
    }
}

// entry point: wrap everything in <root> and print XML
void to_xml(Node *n, int d) {
    printf("<root>\n");
    if (n->kind == OBJ) {
        for (Kids *k = n->kids; k; k = k->next)
            xml_inner(k->node, NULL, d + 1);
    } else {
        xml_inner(n, NULL, d + 1);
    }
    printf("</root>\n");
}

// free the whole AST recursively
void free_node(Node *n) {
    if (!n) return;
    free(n->val);
    free(n->key);
    Kids *k = n->kids;
    while (k) {
        Kids *nx = k->next;
        free_node(k->node);
        free(k);
        k = nx;
    }
    free(n);
}
