/*--------------------------------------------------*/
/* File: TINY.flex                                  */
/* Flex scanner specification for the C- language   */
/* Fixes:                                           */
/*   - C-style block comment handling (was broken)  */
/*   - Added all missing C- operators and delims    */
/*   - Removed all TINY-only keywords               */
/*   - Single = is ASSIGN; == is EQ                 */
/*--------------------------------------------------*/

%{
#include "globals.h"
#include "util.h"
#include "scan.h"

/* tokenString is defined in main.c and declared extern in scan.h */
%}

/* ---- start condition for block comments ---- */
%x COMMENT

/* ---- helper definitions ---- */
digit       [0-9]
number      {digit}+
letter      [a-zA-Z]
identifier  {letter}({letter}|{digit})*
newline     \n
whitespace  [ \t\r]+

%%

    /* -------- C- reserved words -------- */
"if"        { return IF;     }
"else"      { return ELSE;   }
"int"       { return INT;    }
"void"      { return VOID;   }
"while"     { return WHILE;  }
"return"    { return RETURN; }

    /* -------- two-character operators (must come before single-char) -------- */
"=="        { return EQ;     }
"!="        { return NEQ;    }
"<="        { return LE;     }
">="        { return GE;     }

    /* -------- single-character operators -------- */
"="         { return ASSIGN; }
"<"         { return LT;     }
">"         { return GT;     }
"+"         { return PLUS;   }
"-"         { return MINUS;  }
"*"         { return TIMES;  }
"/"         { return OVER;   }

    /* -------- delimiters -------- */
"("         { return LPAREN;   }
")"         { return RPAREN;   }
"["         { return LBRACKET; }
"]"         { return RBRACKET; }
"{"         { return LBRACE;   }
"}"         { return RBRACE;   }
";"         { return SEMI;     }
","         { return COMMA;    }

    /* -------- identifiers and numbers -------- */
{number}    { return NUM; }
{identifier}{ return ID;  }

    /* -------- C-style block comments /* ... */ -------- */
    /*
     * FIX: The original scanner used '}' as the comment terminator,
     * which is completely wrong. We use a start condition instead.
     * On seeing "/*" we enter <COMMENT> state and stay there,
     * counting newlines, until we see "* /".
     */
"/*"                { BEGIN(COMMENT); }
<COMMENT>"*/"       { BEGIN(INITIAL); }
<COMMENT>\n         { lineno++;       }
<COMMENT>.          { /* consume everything inside comment */ }
<COMMENT><<EOF>>    {
                      fprintf(listing,
                        "ERROR: unterminated comment at line %d\n", lineno);
                      return ERROR;
                    }

    /* -------- whitespace and newlines -------- */
{newline}   { lineno++; }
{whitespace}{ /* skip */ }

    /* -------- anything else is an error -------- */
.           { return ERROR; }

%%

/* yywrap is called at EOF; returning 1 tells flex we are done */
int yywrap(void) { return 1; }
