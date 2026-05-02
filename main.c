/****************************************************/
/* File: main.c                                     */
/* Main program for the C- scanner                  */
/* Usage: ./scanner [sourcefile]                    */
/*   Default source file: tiny.txt                  */
/*   Output always written to: result.txt           */
/* Compiler Construction: Principles and Practice   */
/* Kenneth C. Louden (adapted for C-)               */
/****************************************************/

#include "globals.h"
#include "util.h"
#include "scan.h"

/*----------------------------------------------------*/
/* Global variable definitions (extern in globals.h)  */
/*----------------------------------------------------*/
FILE *source  = NULL;
FILE *listing = NULL;
FILE *code    = NULL;
int   lineno  = 0;

/* Defined here; declared extern in scan.h */
char tokenString[MAXTOKENLEN + 1];

int EchoSource   = FALSE;
int TraceScan    = TRUE;
int TraceParse   = FALSE;
int TraceAnalyze = FALSE;
int TraceCode    = FALSE;
int Error        = FALSE;

/*----------------------------------------------------*/
/* Source filename — default overridable via argv[1]  */
/*----------------------------------------------------*/
static const char *srcFile = "tiny.txt";

/*----------------------------------------------------*/
/* Scanner interface (lex.yy.c)                       */
/*----------------------------------------------------*/
extern int   yylex(void);
extern char *yytext;
extern FILE *yyin;

/*----------------------------------------------------*/
/* getToken()                                         */
/*----------------------------------------------------*/
TokenType getToken(void)
{
    static int firstTime = TRUE;
    TokenType  currentToken;

    if (firstTime)
    {
        firstTime = FALSE;
        lineno    = 1;

        source = fopen(srcFile, "r");
        if (source == NULL)
        {
            fprintf(stderr, "ERROR: cannot open source file '%s'\n", srcFile);
            exit(1);
        }

        listing = fopen("result.txt", "w");
        if (listing == NULL)
        {
            fprintf(stderr, "ERROR: cannot open output file 'result.txt'\n");
            fclose(source);
            exit(1);
        }

        yyin = source;
    }

    currentToken = (TokenType)yylex();

    strncpy(tokenString, yytext ? yytext : "", MAXTOKENLEN);
    tokenString[MAXTOKENLEN] = '\0';

    if (TraceScan)
    {
        fprintf(listing, "\t%d: ", lineno);
        printToken(currentToken, tokenString);
    }

    return currentToken;
}

/*----------------------------------------------------*/
/* main()                                             */
/*----------------------------------------------------*/
int main(int argc, char *argv[])
{
    if (argc > 1)
        srcFile = argv[1];

    printf("C- Scanner starting...\n");
    printf("Source : %s\n", srcFile);
    printf("Output : result.txt\n\n");

    TokenType tok;
    /* getToken() already prints ENDFILE/ERROR via TraceScan,
     * so we just drive the loop until termination. */
    do
    {
        tok = getToken();
    } while (tok != ENDFILE && tok != ERROR);

    printf("Scanning complete. Results written to result.txt\n");

    if (listing) fclose(listing);
    if (source)  fclose(source);

    return 0;
}
