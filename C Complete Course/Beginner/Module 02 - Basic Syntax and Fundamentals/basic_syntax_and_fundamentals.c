/*
 * Module 02: Basic Syntax and Fundamentals        (C17)
 * Demonstrates: keywords/identifiers, variables, constants, naming,
 * comments, statements vs expressions, escape sequences, tokens.
 */
#include <stdio.h>

#define MAX_STUDENTS 30          /* object-like macro constant (no type, no memory) */

/* Demo 1: identifiers and naming conventions */
static void demo_identifiers(void)
{
    int student_count = 12;      /* snake_case: common C style */
    int _hidden = 1;             /* legal, but leading underscore is risky in file scope */
    int value2 = 2;              /* digits allowed after the first character */
    /* int 2value;  <- illegal: cannot start with a digit  */
    /* int float;   <- illegal: 'float' is a keyword       */
    printf("=== Demo 1: identifiers ===\n");
    printf("student_count=%d _hidden=%d value2=%d\n", student_count, _hidden, value2);
    printf("C is case-sensitive: Total and total are different names.\n");
}

/* Demo 2: variables and constants */
static void demo_variables_constants(void)
{
    int age = 19;                /* variable: declaration + initialization */
    age = age + 1;               /* variables can change */
    const double PI_APPROX = 3.14159;  /* const: read-only after initialization */
    enum { DAYS_IN_WEEK = 7 };   /* enum constant: a true integer constant expression */
    printf("\n=== Demo 2: variables and constants ===\n");
    printf("age=%d PI_APPROX=%.5f DAYS_IN_WEEK=%d MAX_STUDENTS=%d\n",
           age, PI_APPROX, DAYS_IN_WEEK, MAX_STUDENTS);
}

/* Demo 3: statements vs expressions */
static void demo_expressions(void)
{
    int a = 5, b = 3;
    int c = a * b + 2;           /* declaration statement containing an expression */
    c += 1;                      /* expression statement */
    ;                            /* null statement (legal, does nothing) */
    {                            /* compound statement (block) */
        int inner = c * 2;
        printf("\n=== Demo 3: statements and expressions ===\n");
        printf("a*b+2+1 = %d, inner = %d\n", c, inner);
    }
    printf("The expression (a > b) has value %d (true is 1)\n", a > b);
}

/* Demo 4: escape sequences */
static void demo_escapes(void)
{
    printf("\n=== Demo 4: escape sequences ===\n");
    printf("Tab:\t| Quote: \" | Backslash: \\ | Percent: %% | Apostrophe: \'\n");
    printf("Hex escape \\x41 = \x41, octal escape \\101 = \101\n");
    printf("Two lines:\nsecond line\n");
}

/* Demo 5: character sets and characters as numbers */
static void demo_characters(void)
{
    char c = 'A';
    printf("\n=== Demo 5: character set ===\n");
    printf("'%c' has the code %d on this system\n", c, c);
    printf("Letters after 'A': %c %c %c\n", c + 1, c + 2, c + 3);
    printf("Digit char '7' minus '0' = %d (digits are contiguous in every C charset)\n", '7' - '0');
}

/* Demo 6: tokens. This one line contains these tokens (spaces between them optional):
   keyword `int`, identifier `total`, operator `=`, constant `10`, punctuator `;` */
static void demo_tokens(void)
{
    int total = 10;              /* tokens: int | total | = | 10 | ; */
    printf("\n=== Demo 6: tokens ===\n");
    printf("String literal token with total=%d, plus the comment above is NOT a token (removed early).\n", total);
    printf("Categories: keywords, identifiers, constants, string literals, operators, punctuators.\n");
}

int main(void)
{
    demo_identifiers();
    demo_variables_constants();
    demo_expressions();
    demo_escapes();
    demo_characters();
    demo_tokens();
    return 0;
}
