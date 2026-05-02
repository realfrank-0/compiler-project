/****************************************************/
/* File: util.h                                     */
/* Utility functions for the C- compiler            */
/* Compiler Construction: Principles and Practice   */
/* Kenneth C. Louden (adapted for C-)               */
/****************************************************/

#ifndef _UTIL_H_
#define _UTIL_H_

void     printToken(TokenType, const char *);
TreeNode *newStmtNode(StmtKind);
TreeNode *newExpNode(ExpKind);
char     *copyString(char *);
void     printTree(TreeNode *);

#endif /* _UTIL_H_ */
