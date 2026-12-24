/*
 * Module 06: Conditional Statements                (C17)
 * Demonstrates: if, if-else, nested if, else-if ladder, switch (with
 * fall-through, default, nested switch) and conditional expressions.
 */
#include <stdio.h>
#include <ctype.h>

static void demo_if(int temperature)
{
    printf("temperature=%d: ", temperature);
    if (temperature > 30)
        printf("hot\n");
    if (temperature <= 30) {             /* always use braces: prevents "dangling" bugs */
        printf("not hot\n");
    }
}

static const char *demo_if_else(int n)
{
    if (n % 2 == 0) return "even";
    else            return "odd";
}

static const char *demo_nested(int age, int has_ticket)
{
    if (age >= 18) {
        if (has_ticket) return "admitted";
        else            return "buy a ticket";
    } else {
        if (has_ticket) return "admitted with guardian";
        else            return "denied";
    }
}

static char grade_for(int marks)         /* else-if ladder: first true branch wins */
{
    if (marks < 0 || marks > 100) return '?';
    else if (marks >= 90) return 'A';
    else if (marks >= 80) return 'B';
    else if (marks >= 70) return 'C';
    else if (marks >= 60) return 'D';
    else                  return 'F';
}

static void demo_switch_calc(double a, char op, double b)
{
    switch (op) {
    case '+': printf("%.2f + %.2f = %.2f\n", a, b, a + b); break;
    case '-': printf("%.2f - %.2f = %.2f\n", a, b, a - b); break;
    case '*': printf("%.2f * %.2f = %.2f\n", a, b, a * b); break;
    case '/':
        if (b == 0.0) printf("division by zero rejected\n");
        else          printf("%.2f / %.2f = %.2f\n", a, b, a / b);
        break;
    default:  printf("unknown operator '%c'\n", op); break;
    }
}

static void demo_switch_fallthrough(char ch)
{
    ch = (char)tolower((unsigned char)ch);
    switch (ch) {                        /* deliberate, documented fall-through */
    case 'a': case 'e': case 'i': case 'o': case 'u':
        printf("'%c' is a vowel\n", ch);
        break;
    default:
        if (isalpha((unsigned char)ch)) printf("'%c' is a consonant\n", ch);
        else                            printf("'%c' is not a letter\n", ch);
    }
}

static void demo_nested_switch(int dept, int level)
{
    switch (dept) {
    case 1:
        switch (level) {                 /* inner break only leaves the inner switch */
        case 1: printf("Engineering, junior\n"); break;
        case 2: printf("Engineering, senior\n"); break;
        default: printf("Engineering, unknown level\n");
        }
        break;
    case 2: printf("Sales\n"); break;
    default: printf("Unknown department\n");
    }
}

static void demo_conditional_expr(int a, int b)
{
    int bigger = (a > b) ? a : b;
    printf("max(%d,%d)=%d, sign of a: %s\n", a, b, bigger, (a > 0) ? "positive" : (a < 0) ? "negative" : "zero");
}

int main(void)
{
    printf("=== if ===\n");              demo_if(35); demo_if(20);
    printf("\n=== if-else ===\n");       printf("7 is %s, 10 is %s\n", demo_if_else(7), demo_if_else(10));
    printf("\n=== nested if-else ===\n"); printf("%s | %s | %s\n", demo_nested(20, 1), demo_nested(15, 1), demo_nested(15, 0));
    printf("\n=== else-if ladder ===\n"); printf("95->%c 85->%c 72->%c 61->%c 10->%c 120->%c\n", grade_for(95), grade_for(85), grade_for(72), grade_for(61), grade_for(10), grade_for(120));
    printf("\n=== switch ===\n");        demo_switch_calc(8, '+', 2); demo_switch_calc(8, '/', 0); demo_switch_calc(8, '%', 3);
    printf("\n=== switch fall-through ===\n"); demo_switch_fallthrough('E'); demo_switch_fallthrough('k'); demo_switch_fallthrough('7');
    printf("\n=== nested switch ===\n");  demo_nested_switch(1, 2); demo_nested_switch(1, 9); demo_nested_switch(3, 1);
    printf("\n=== conditional expression ===\n"); demo_conditional_expr(4, 9); demo_conditional_expr(-3, -8);
    return 0;
}
