/* Simple Calculator (Beginner project). C17. Reads "number operator number" lines until 'q'. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

static int parse_line(const char *line, double *a, char *op, double *b)
{
    char extra;
    /* %c after a space skips whitespace; trailing %c detects junk */
    return sscanf(line, "%lf %c %lf %c", a, op, b, &extra) == 3;
}

int main(void)
{
    char line[128];
    printf("Simple Calculator. Enter: number operator number  (operators: + - * / %% ^). 'q' quits.\n");
    while (printf("> "), fgets(line, sizeof line, stdin) != NULL) {
        if (line[0] == 'q' || line[0] == 'Q') break;
        double a, b, result; char op;
        if (!parse_line(line, &a, &op, &b)) { printf("Invalid input. Example: 12.5 * 4\n"); continue; }
        switch (op) {
        case '+': result = a + b; break;
        case '-': result = a - b; break;
        case '*': result = a * b; break;
        case '/':
            if (b == 0.0) { printf("Error: division by zero.\n"); continue; }
            result = a / b; break;
        case '%':
            if ((long)b == 0) { printf("Error: modulo by zero.\n"); continue; }
            result = (double)((long)a % (long)b); break;
        case '^': result = pow(a, b); break;
        default: printf("Unknown operator '%c'.\n", op); continue;
        }
        printf("= %g\n", result);
    }
    printf("Goodbye.\n");
    return 0;
}
