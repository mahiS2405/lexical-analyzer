/*
===============================================================================
                         Project : Lexical Analyzer
===============================================================================

Title       : Lexical Analyzer

Description :
    Lexical Analyzer is a console-based C application that reads a C source
    file, identifies tokens, and classifies them into different categories.
    It also detects common lexical errors and reports them with line numbers.

Features :
    1. Keyword & Identifier Recognition
       - Identifies C keywords and user-defined identifiers.

    2. Constant & Literal Recognition
       - Detects integer, floating-point, character, and string constants.

    3. Operator & Symbol Recognition
       - Identifies supported operators and special symbols.

    4. Preprocessor Directive Recognition
       - Reads preprocessor directives beginning with '#'.

    5. Lexical Error Detection
       - Reports invalid characters, malformed constants, and unterminated
         strings or comments with line numbers.

Author      : Mahesh Sindam
===============================================================================
*/

#include "lexar.h"

int main(int argc, char *argv[])
{
    /* Validate command-line arguments. */
    if (argc != 2)
    {
        printf("Invalid number of arguments\n");
        printf("Usage : ./lexar <source_file.c>\n");
        return 1;
    }

    /* Validate the source file extension. */
    const char *extension = strrchr(argv[1], '.');
    if (extension == NULL || strcmp(extension, ".c") != 0)
    {
        printf("Invalid source file\n");
        printf("Usage : ./lexar <.c file>\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        perror("Error opening source file");
        return 1;
    }

    /* Analyze the source file. */
    analyze_file(fp);

    fclose(fp);
    return 0;
}
