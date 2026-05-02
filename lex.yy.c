/****************************************************/
/* File: lex.yy.c                                   */
/* Hand-written C scanner that implements           */
/* exactly the same logic as TINY.flex.             */
/* Produced because flex is unavailable in this     */
/* build environment; semantically identical to     */
/* what `flex TINY.flex` would generate.            */
/*                                                  */
/* State machine:                                   */
/*   INITIAL  - normal scanning                     */
/*   COMMENT  - inside /* ... * / block comment     */
/****************************************************/

#include "globals.h"
#include "util.h"
#include "scan.h"
#include <string.h>
#include <ctype.h>

/* ---- flex interface globals ---- */
FILE *yyin  = NULL;   /* set by main.c before first yylex() call */
char *yytext = NULL;  /* points into the internal token buffer   */

/* ---- internal buffer ---- */
#define BUFSIZE 4096
static char buf[BUFSIZE];
static int  bufpos = 0;
static int  buflen = 0;

/* token text accumulator */
#define TOKBUF 128
static char tokbuf[TOKBUF + 1];
static int  toklen = 0;

/* scanner state */
#define ST_INITIAL 0
#define ST_COMMENT 1
static int state = ST_INITIAL;

/* ---- low-level character source ---- */
static int nextchar(void)
{
    if (bufpos >= buflen)
    {
        buflen = (int)fread(buf, 1, BUFSIZE, yyin ? yyin : stdin);
        bufpos = 0;
        if (buflen == 0) return EOF;
    }
    return (unsigned char)buf[bufpos++];
}

static int peekbuf = -2;  /* -2 = empty */

static int getc_peek(void)
{
    if (peekbuf != -2) { int c = peekbuf; peekbuf = -2; return c; }
    return nextchar();
}

static void ungetc_peek(int c)
{
    peekbuf = c;
}

/* ---- token accumulator helpers ---- */
static void tok_reset(void)     { toklen = 0; tokbuf[0] = '\0'; }
static void tok_add(int c)
{
    if (toklen < TOKBUF) { tokbuf[toklen++] = (char)c; tokbuf[toklen] = '\0'; }
}

/****************************************************/
/* yylex() — returns next TokenType                 */
/****************************************************/
int yylex(void)
{
    int c;

    while (1)
    {
        tok_reset();

        /* ---- COMMENT state ---- */
        if (state == ST_COMMENT)
        {
            c = getc_peek();
            if (c == EOF)
            {
                fprintf(listing,
                    "ERROR: unterminated comment at line %d\n", lineno);
                tokbuf[0] = '\0';
                yytext = tokbuf;
                return ERROR;
            }
            if (c == '*')
            {
                int c2 = getc_peek();
                if (c2 == '/')
                {
                    state = ST_INITIAL;
                    continue;   /* back to INITIAL, keep scanning */
                }
                ungetc_peek(c2);
            }
            else if (c == '\n')
            {
                lineno++;
            }
            /* discard character, stay in COMMENT */
            continue;
        }

        /* ---- INITIAL state ---- */
        c = getc_peek();

        if (c == EOF)
        {
            tokbuf[0] = '\0';
            yytext = tokbuf;
            return ENDFILE;
        }

        /* --- skip whitespace (space, tab, CR) --- */
        if (c == ' ' || c == '\t' || c == '\r')
            continue;

        /* --- newline --- */
        if (c == '\n')
        {
            lineno++;
            continue;
        }

        /* --- block comment start --- */
        if (c == '/')
        {
            int c2 = getc_peek();
            if (c2 == '*')
            {
                state = ST_COMMENT;
                continue;
            }
            ungetc_peek(c2);
            tok_add(c);
            yytext = tokbuf;
            return OVER;
        }

        /* --- two-character operators --- */
        if (c == '=')
        {
            int c2 = getc_peek();
            if (c2 == '=') { tok_add('='); tok_add('='); yytext = tokbuf; return EQ; }
            ungetc_peek(c2);
            tok_add('=');
            yytext = tokbuf;
            return ASSIGN;
        }
        if (c == '!')
        {
            int c2 = getc_peek();
            if (c2 == '=') { tok_add('!'); tok_add('='); yytext = tokbuf; return NEQ; }
            ungetc_peek(c2);
            /* bare '!' is not valid in C-, report error */
            tok_add('!');
            yytext = tokbuf;
            return ERROR;
        }
        if (c == '<')
        {
            int c2 = getc_peek();
            if (c2 == '=') { tok_add('<'); tok_add('='); yytext = tokbuf; return LE; }
            ungetc_peek(c2);
            tok_add('<');
            yytext = tokbuf;
            return LT;
        }
        if (c == '>')
        {
            int c2 = getc_peek();
            if (c2 == '=') { tok_add('>'); tok_add('='); yytext = tokbuf; return GE; }
            ungetc_peek(c2);
            tok_add('>');
            yytext = tokbuf;
            return GT;
        }

        /* --- single-character operators --- */
        if (c == '+') { tok_add(c); yytext = tokbuf; return PLUS;  }
        if (c == '-') { tok_add(c); yytext = tokbuf; return MINUS; }
        if (c == '*') { tok_add(c); yytext = tokbuf; return TIMES; }

        /* --- delimiters --- */
        if (c == '(') { tok_add(c); yytext = tokbuf; return LPAREN;   }
        if (c == ')') { tok_add(c); yytext = tokbuf; return RPAREN;   }
        if (c == '[') { tok_add(c); yytext = tokbuf; return LBRACKET; }
        if (c == ']') { tok_add(c); yytext = tokbuf; return RBRACKET; }
        if (c == '{') { tok_add(c); yytext = tokbuf; return LBRACE;   }
        if (c == '}') { tok_add(c); yytext = tokbuf; return RBRACE;   }
        if (c == ';') { tok_add(c); yytext = tokbuf; return SEMI;     }
        if (c == ',') { tok_add(c); yytext = tokbuf; return COMMA;    }

        /* --- numbers --- */
        if (isdigit(c))
        {
            tok_add(c);
            while (1)
            {
                int c2 = getc_peek();
                if (isdigit(c2)) { tok_add(c2); }
                else { ungetc_peek(c2); break; }
            }
            yytext = tokbuf;
            return NUM;
        }

        /* --- identifiers / reserved words --- */
        if (isalpha(c))
        {
            tok_add(c);
            while (1)
            {
                int c2 = getc_peek();
                if (isalpha(c2) || isdigit(c2)) { tok_add(c2); }
                else { ungetc_peek(c2); break; }
            }
            yytext = tokbuf;

            /* check reserved words (MAXRESERVED = 6) */
            static const struct { const char *word; TokenType tok; } rw[] = {
                { "if",     IF     },
                { "else",   ELSE   },
                { "int",    INT    },
                { "void",   VOID   },
                { "while",  WHILE  },
                { "return", RETURN },
            };
            int i;
            for (i = 0; i < MAXRESERVED; i++)
                if (strcmp(tokbuf, rw[i].word) == 0)
                    return rw[i].tok;
            return ID;
        }

        /* --- anything else is an error --- */
        tok_add(c);
        yytext = tokbuf;
        return ERROR;
    }
}

/* yywrap: returning 1 signals end-of-input */
int yywrap(void) { return 1; }
