%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"

int yycolumn = 1;
#define YY_USER_ACTION yycolumn += yyleng;

// growable buffer for building string literals
static char  *buf  = NULL;
static size_t bsz  = 0;
static size_t blen = 0;

static void buf_reset(void) {
    blen = 0;
    if (!buf) { bsz = 256; buf = malloc(bsz); }
}
static void buf_push(char c) {
    if (blen + 2 > bsz) { bsz *= 2; buf = realloc(buf, bsz); }
    buf[blen++] = c;
}
static void buf_puts(const char *s) { while (*s) buf_push(*s++); }
static char *buf_done(void) { buf[blen] = '\0'; return strdup(buf); }
%}

%option noyywrap nounput noinput yylineno
%x STR

%%

[ \t\r]+    { }
\n          { yycolumn = 1; }

"{"         { return LBRACE;   }
"}"         { return RBRACE;   }
"["         { return LBRACKET; }
"]"         { return RBRACKET; }
":"         { return COLON;    }
","         { return COMMA;    }

"true"      { yylval.str = strdup("true");  return TOK_TRUE;  }
"false"     { yylval.str = strdup("false"); return TOK_FALSE; }
"null"      { return TOK_NULL; }

-?(0|[1-9][0-9]*)(\.[0-9]+)?([eE][+-]?[0-9]+)? {
    yylval.str = strdup(yytext); return NUMBER;
}

\"  { buf_reset(); BEGIN(STR); }

<STR>{
    \"                   { yylval.str = buf_done(); BEGIN(INITIAL); return STRING; }
    "\\\""               { buf_push('"');  }
    "\\\\"               { buf_push('\\'); }
    "\\n"                { buf_push('\n'); }
    "\\t"                { buf_push('\t'); }
    "\\r"                { buf_push('\r'); }
    "\\b"                { buf_push('\b'); }
    "\\f"                { buf_push('\f'); }
    "\\/"                { buf_push('/');  }

    "\\u"[0-9A-Fa-f]{4} {
        unsigned int cp = 0;
        sscanf(yytext + 2, "%4x", &cp);
        if      (cp < 0x80)  { buf_push((char)cp); }
        else if (cp < 0x800) { buf_push((char)(0xC0|(cp>>6))); buf_push((char)(0x80|(cp&0x3F))); }
        else                 { buf_push((char)(0xE0|(cp>>12))); buf_push((char)(0x80|((cp>>6)&0x3F))); buf_push((char)(0x80|(cp&0x3F))); }
    }

    "\\". {
        fprintf(stderr, "Error: invalid escape '%s' at line %d, col %d\n", yytext, yylineno, yycolumn);
        exit(1);
    }

    \n      { fprintf(stderr, "Error: unterminated string at line %d\n", yylineno); exit(1); }
    <<EOF>> { fprintf(stderr, "Error: unterminated string at EOF\n"); exit(1); }

    [^\"\\\n]+ { buf_puts(yytext); }
}

. {
    fprintf(stderr, "Error: unexpected character '%s' at line %d, col %d\n", yytext, yylineno, yycolumn);
    exit(1);
}

%%
