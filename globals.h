/****************************************************/
/* File: globals.h                                  */
/* Global types and vars for C- compiler            */
/* Compiler Construction: Principles and Practice   */
/* Kenneth C. Louden (adapted for C-)               */
/****************************************************/

#ifndef _GLOBALS_H_
#define _GLOBALS_H_

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#ifndef FALSE
#define FALSE 0
#endif

#ifndef TRUE
#define TRUE 1
#endif

/* MAXRESERVED = the number of reserved words */
#define MAXRESERVED 6

typedef enum
{
    /* book-keeping tokens */
    ENDFILE, ERROR,

    /* C- reserved words ONLY (TINY keywords removed) */
    IF, ELSE, INT, VOID, WHILE, RETURN,

    /* multicharacter tokens */
    ID, NUM,

    /* operators */
    ASSIGN,   /* =  */
    EQ,       /* == */
    NEQ,      /* != */
    LT,       /* <  */
    LE,       /* <= */
    GT,       /* >  */
    GE,       /* >= */
    PLUS,     /* +  */
    MINUS,    /* -  */
    TIMES,    /* *  */
    OVER,     /* /  */

    /* delimiters */
    LPAREN,   /* (  */
    RPAREN,   /* )  */
    LBRACKET, /* [  */
    RBRACKET, /* ]  */
    LBRACE,   /* {  */
    RBRACE,   /* }  */
    SEMI,     /* ;  */
    COMMA     /* ,  */

} TokenType;

/* All globals declared extern here; defined once in main.c */
extern FILE *source;  /* source code text file  */
extern FILE *listing; /* listing output file     */
extern FILE *code;    /* TM simulator code file  */
extern int   lineno;  /* current source line     */

/**************************************************/
/***********   Syntax tree for parsing ************/
/**************************************************/

typedef enum { StmtK, ExpK } NodeKind;
typedef enum { IfK, RepeatK, AssignK, ReadK, WriteK } StmtKind;
typedef enum { OpK, ConstK, IdK } ExpKind;

typedef enum { Void, Integer, Boolean } ExpType;

#define MAXCHILDREN 3

typedef struct treeNode
{
    struct treeNode *child[MAXCHILDREN];
    struct treeNode *sibling;
    int lineno;
    NodeKind nodekind;
    union { StmtKind stmt; ExpKind exp; } kind;
    union { TokenType op; int val; char *name; } attr;
    ExpType type;
} TreeNode;

/**************************************************/
/***********   Flags for tracing       ************/
/**************************************************/

extern int EchoSource;
extern int TraceScan;
extern int TraceParse;
extern int TraceAnalyze;
extern int TraceCode;
extern int Error;

#endif /* _GLOBALS_H_ */
