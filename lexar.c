#include "lexar.h"

/* Checks whether the given word is a C keyword. */
int is_keyword(const char *word)
{
    const char *keywords[] =
    {
        "auto", "break", "case", "char", "const",
        "continue", "default", "do", "double", "else",
        "enum", "extern", "float", "for", "goto",
        "if", "int", "long", "register", "return",
        "short", "signed", "sizeof", "static", "struct",
        "switch", "typedef", "union", "unsigned", "void",
        "volatile", "while"
    };

    int count = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < count; i++)
    {
        if (strcmp(word, keywords[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}

/* Appends a character without writing beyond the lexeme buffer. */
static void append_char(char lexeme[], int *index, size_t size,
    int ch, int *overflow)
{
    if (*index < (int)size - 1)
    {
        lexeme[*index] = (char)ch;
        (*index)++;
    }
    else
    {
        *overflow = 1;
    }

    lexeme[*index] = '\0';
}

/* Keeps character classification safe when the input reaches EOF. */
static int is_alpha_char(int ch)
{
    return ch != EOF && isalpha((unsigned char)ch);
}

static int is_digit_char(int ch)
{
    return ch != EOF && isdigit((unsigned char)ch);
}

static int is_alnum_char(int ch)
{
    return ch != EOF && isalnum((unsigned char)ch);
}

/* Checks the escape sequences supported by this lexer. */
static int is_valid_escape(int ch)
{
    return ch == 'n' || ch == 't' || ch == 'r' || ch == '\\' ||
        ch == '\'' || ch == '"' || ch == '0';
}

/* Prints a token and its type. */
void print_token(Token token)
{
    printf("%-30s ", token.lexeme);

    switch (token.type)
    {
        case KEYWORD:
            printf("KEYWORD\n");
            break;

        case IDENTIFIER:
            printf("IDENTIFIER\n");
            break;

        case INTEGER_CONSTANT:
            printf("INTEGER_CONSTANT\n");
            break;

        case FLOATING_CONSTANT:
            printf("FLOATING_CONSTANT\n");
            break;

        case CHARACTER_CONSTANT:
            printf("CHARACTER_CONSTANT\n");
            break;

        case STRING_LITERAL:
            printf("STRING_LITERAL\n");
            break;

        case OPERATOR:
            printf("OPERATOR\n");
            break;

        case SPECIAL_SYMBOL:
            printf("SPECIAL_SYMBOL\n");
            break;

        case PREPROCESSOR_DIRECTIVE:
            printf("PREPROCESSOR_DIRECTIVE\n");
            break;

        case INVALID:
            printf("INVALID\n");
            break;
    }
}

/* Adds a token to the token array. */
void add_token(Token tokens[], int *count, const char *lexeme, TokenType type)
{
    if (tokens == NULL || count == NULL || lexeme == NULL ||
        *count >= MAX_TOKENS)
    {
        return;
    }

    snprintf(tokens[*count].lexeme, sizeof(tokens[*count].lexeme), "%s", lexeme);
    tokens[*count].type = type;
    (*count)++;
}

/* Reads the source file, identifies tokens, and reports lexical errors. */
void analyze_file(FILE *fp)
{
    Token tokens[MAX_TOKENS];
    int token_count = 0;
    int line_number = 1;
    int ch;

    if (fp == NULL)
    {
        printf("Error: Invalid source file pointer\n");
        return;
    }

    printf("%-30s %s\n", "LEXEME", "TOKEN TYPE");
    printf("----------------------------------------------------------\n");

    while ((ch = fgetc(fp)) != EOF)
    {
        /* Handle whitespace. */
        if (isspace((unsigned char)ch))
        {
            if (ch == '\n')
            {
                line_number++;
            }
            continue;
        }

        if (token_count >= MAX_TOKENS)
        {
            printf("Error: Maximum token limit reached\n");
            break;
        }

        /* Identifier / Keyword. */
        if (is_alpha_char(ch) || ch == '_')
        {
            char lexeme[MAX_LEXEME] = {0};
            int i = 0;
            int overflow = 0;

            while (is_alpha_char(ch) || is_digit_char(ch) || ch == '_')
            {
                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                ch = fgetc(fp);
            }

            if (overflow)
            {
                printf("Lexical Error at line %d: Identifier exceeds maximum length\n",
                    line_number);
                add_token(tokens, &token_count, lexeme, INVALID);
            }
            else if (is_keyword(lexeme))
            {
                add_token(tokens, &token_count, lexeme, KEYWORD);
            }
            else
            {
                add_token(tokens, &token_count, lexeme, IDENTIFIER);
            }

            if (ch != EOF)
            {
                ungetc(ch, fp);
            }
        }

        /* Integer / Floating-point Constant. */
        else if (is_digit_char(ch))
        {
            char lexeme[MAX_LEXEME] = {0};
            int i = 0;
            int flag = 0;
            int overflow = 0;

            while (is_digit_char(ch) || ch == '.')
            {
                if (ch == '.')
                {
                    flag++;

                    if (flag > 1)
                    {
                        append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                        ch = fgetc(fp);

                        while (is_digit_char(ch) || ch == '.')
                        {
                            append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                            ch = fgetc(fp);
                        }

                        add_token(tokens, &token_count, lexeme, INVALID);

                        break;
                    }
                }

                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                ch = fgetc(fp);
            }

            if (flag <= 1)
            {
                /* Number followed by an alphabetic character. */
                if (is_alpha_char(ch) || ch == '_')
                {
                    while (is_alnum_char(ch) || ch == '_')
                    {
                        append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                        ch = fgetc(fp);
                    }

                    add_token(tokens, &token_count, lexeme, INVALID);
                }
                else if (overflow)
                {
                    printf("Lexical Error at line %d: Numeric constant exceeds maximum length\n",
                        line_number);
                    add_token(tokens, &token_count, lexeme, INVALID);
                }
                else if (flag == 1)
                {
                    if (lexeme[i - 1] == '.')
                    {
                        add_token(tokens, &token_count, lexeme, INVALID);
                    }
                    else
                    {
                        add_token(tokens, &token_count, lexeme, FLOATING_CONSTANT);
                    }
                }
                else
                {
                    add_token(tokens, &token_count, lexeme, INTEGER_CONSTANT);
                }
            }

            if (ch != EOF)
            {
                ungetc(ch, fp);
            }
        }

        /* String Literal. */
        else if (ch == '"')
        {
            char lexeme[MAX_LEXEME] = {0};
            int i = 0;
            int closed = 0;
            int overflow = 0;

            append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
            ch = fgetc(fp);

            while (ch != EOF && ch != '\n')
            {
                if (ch == '\\')
                {
                    append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                    ch = fgetc(fp);

                    if (ch != EOF)
                    {
                        if (ch == '\n')
                        {
                            line_number++;
                        }
                        append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                        ch = fgetc(fp);
                    }
                    continue;
                }

                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);

                if (ch == '"')
                {
                    closed = 1;
                    break;
                }

                ch = fgetc(fp);
            }

            if (ch == '\n')
            {
                line_number++;
            }

            if (closed && !overflow)
            {
                add_token(tokens, &token_count, lexeme, STRING_LITERAL);
            }
            else
            {
                if (!closed)
                {
                    printf("Lexical Error at line %d: Unterminated string literal\n",
                        line_number - (ch == '\n'));
                }
                else
                {
                    printf("Lexical Error at line %d: String literal exceeds maximum length\n",
                        line_number);
                }
                add_token(tokens, &token_count, lexeme, INVALID);
            }
        }

        /* Character Constant. */
        else if (ch == '\'')
        {
            char lexeme[MAX_LEXEME] = {0};
            int i = 0;
            int valid = 0;
            int closed = 0;
            int overflow = 0;

            append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
            ch = fgetc(fp);

            /* Escape sequence or normal character. */
            if (ch == '\\')
            {
                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                ch = fgetc(fp);

                if (ch != EOF && ch != '\n')
                {
                    append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                    valid = is_valid_escape(ch);
                    ch = fgetc(fp);
                }
            }
            else if (ch != EOF && ch != '\n' && ch != '\'')
            {
                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                valid = 1;
                ch = fgetc(fp);
            }

            if (ch == '\'')
            {
                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                closed = 1;
            }
            else
            {
                valid = 0;

                while (ch != EOF && ch != '\n' && ch != '\'')
                {
                    append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                    ch = fgetc(fp);
                }

                if (ch == '\'')
                {
                    append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                    closed = 1;
                }
            }

            if (ch == '\n')
            {
                line_number++;
            }

            if (valid && closed && !overflow)
            {
                add_token(tokens, &token_count, lexeme, CHARACTER_CONSTANT);
            }
            else
            {
                printf("Lexical Error at line %d: Invalid character constant '%s'\n",
                    line_number - (ch == '\n'), lexeme);
                add_token(tokens, &token_count, lexeme, INVALID);
            }
        }

        /* Operators. */
        else if (ch == '+' || ch == '-' || ch == '*' ||
            ch == '/' || ch == '%' || ch == '=' ||
            ch == '<' || ch == '>' || ch == '!' ||
            ch == '&' || ch == '|')
        {
            int next = fgetc(fp);

            /* Single-line comment. */
            if (ch == '/' && next == '/')
            {
                while (ch != '\n' && ch != EOF)
                {
                    ch = fgetc(fp);
                }

                if (ch == '\n')
                {
                    line_number++;
                }
                continue;
            }

            /* Multi-line comment. */
            if (ch == '/' && next == '*')
            {
                int closed = 0;
                int comment_line = line_number;

                while (1)
                {
                    ch = fgetc(fp);

                    if (ch == EOF)
                    {
                        break;
                    }

                    if (ch == '\n')
                    {
                        line_number++;
                    }

                    if (ch == '*')
                    {
                        next = fgetc(fp);

                        if (next == '/')
                        {
                            closed = 1;
                            break;
                        }
                        else if (next != EOF)
                        {
                            ungetc(next, fp);
                        }
                    }
                }

                if (!closed)
                {
                    printf("Lexical Error at line %d: Unterminated comment\n",
                        comment_line);
                }
                continue;
            }

            if ((ch == '+' && (next == '+' || next == '=')) ||
                (ch == '-' && (next == '-' || next == '=')) ||
                (ch == '*' && next == '=') ||
                (ch == '/' && next == '=') ||
                (ch == '%' && next == '=') ||
                (ch == '=' && next == '=') ||
                (ch == '!' && next == '=') ||
                (ch == '<' && next == '=') ||
                (ch == '>' && next == '=') ||
                (ch == '&' && next == '&') ||
                (ch == '|' && next == '|'))
            {
                char lexeme[3];
                lexeme[0] = (char)ch;
                lexeme[1] = (char)next;
                lexeme[2] = '\0';
                add_token(tokens, &token_count, lexeme, OPERATOR);
            }
            else
            {
                char lexeme[2];
                lexeme[0] = (char)ch;
                lexeme[1] = '\0';
                add_token(tokens, &token_count, lexeme, OPERATOR);

                if (next != EOF)
                {
                    ungetc(next, fp);
                }
            }
        }

        /* Special Symbols. */
        else if (ch == '(' || ch == ')' ||
            ch == '{' || ch == '}' ||
            ch == '[' || ch == ']' ||
            ch == ';' || ch == ',' ||
            ch == ':')
        {
            char lexeme[2];
            lexeme[0] = (char)ch;
            lexeme[1] = '\0';
            add_token(tokens, &token_count, lexeme, SPECIAL_SYMBOL);
        }

        /* Dot / Invalid floating-point constant. */
        else if (ch == '.')
        {
            char lexeme[MAX_LEXEME] = {0};
            int i = 0;
            int overflow = 0;

            append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
            ch = fgetc(fp);

            if (is_digit_char(ch))
            {
                while (is_digit_char(ch))
                {
                    append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                    ch = fgetc(fp);
                }

                printf("Lexical Error at line %d: Invalid number '%s'\n",
                    line_number, lexeme);
                add_token(tokens, &token_count, lexeme, INVALID);
            }
            else
            {
                add_token(tokens, &token_count, lexeme, SPECIAL_SYMBOL);
            }

            if (ch != EOF)
            {
                ungetc(ch, fp);
            }
        }

        /* Preprocessor Directive. */
        else if (ch == '#')
        {
            char lexeme[MAX_LEXEME] = {0};
            int i = 0;
            int overflow = 0;

            append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
            ch = fgetc(fp);

            while (ch != '\n' && ch != EOF)
            {
                append_char(lexeme, &i, sizeof(lexeme), ch, &overflow);
                ch = fgetc(fp);
            }

            if (ch == '\n')
            {
                line_number++;
            }

            if (overflow)
            {
                printf("Lexical Error at line %d: Preprocessor directive exceeds maximum length\n",
                    line_number - (ch == '\n'));
                add_token(tokens, &token_count, lexeme, INVALID);
            }
            else
            {
                add_token(tokens, &token_count, lexeme, PREPROCESSOR_DIRECTIVE);
            }
        }

        /* Invalid character. */
        else
        {
            char lexeme[2];
            lexeme[0] = (char)ch;
            lexeme[1] = '\0';

            printf("Lexical Error at line %d: Invalid character '%c'\n",
                line_number, ch);
            add_token(tokens, &token_count, lexeme, INVALID);
        }
    }

    /* Display all identified tokens. */
    for (int i = 0; i < token_count; i++)
    {
        print_token(tokens[i]);
    }
}
