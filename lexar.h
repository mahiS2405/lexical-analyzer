#ifndef LEXAR_H
#define LEXAR_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Maximum number of tokens and characters stored for each lexeme. */
#define MAX_TOKENS 1000
#define MAX_LEXEME 100

/* Token types. */
typedef enum
{
    KEYWORD,
    IDENTIFIER,
    INTEGER_CONSTANT,
    FLOATING_CONSTANT,
    CHARACTER_CONSTANT,
    STRING_LITERAL,
    OPERATOR,
    SPECIAL_SYMBOL,
    PREPROCESSOR_DIRECTIVE,
    INVALID
} TokenType;

/* Stores a lexeme and its corresponding token type. */
typedef struct
{
    char lexeme[MAX_LEXEME];
    TokenType type;
} Token;

/* Function declarations. */
int is_keyword(const char *word);
void print_token(Token token);
void add_token(Token tokens[], int *count, const char *lexeme, TokenType type);
void analyze_file(FILE *fp);

#endif
