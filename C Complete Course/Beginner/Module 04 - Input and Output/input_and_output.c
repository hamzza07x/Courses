/*
 * Module 04: Input and Output                      (C17)
 * Reads from stdin. Sample input is shown in the README.
 * Demonstrates: printf, scanf with return-value checks, getchar/putchar,
 * fgets, puts, and safe numeric input validation.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>

static void flush_line(void)            /* discard the rest of the current input line */
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

/* Read a line safely and convert to int. Returns 1 on success, 0 on bad input. */
static int read_int(const char *prompt, int *out)
{
    char buf[64];
    char *end;
    long v;
    printf("%s", prompt);
    if (fgets(buf, sizeof buf, stdin) == NULL) return 0;       /* EOF or error */
    errno = 0;
    v = strtol(buf, &end, 10);
    if (end == buf) return 0;                                  /* no digits */
    while (*end == ' ' || *end == '\t') end++;
    if (*end != '\n' && *end != '\0') return 0;                /* trailing garbage */
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX) return 0;
    *out = (int)v;
    return 1;
}

static void demo_printf(void)
{
    printf("=== Demo 1: printf and format specifiers ===\n");
    printf("int %d | unsigned %u | hex %x | octal %o | char %c\n", -42, 42u, 255, 8, 'Z');
    printf("float %f | 2 decimals %.2f | scientific %e | width [%8.3f] | left [%-8d]|\n", 3.14159, 2.71828, 12345.678, 3.14159, 42);
    printf("string %s | size_t %zu | pointer-free %%: 100%%\n", "text", sizeof(int));
}

static void demo_scanf(void)
{
    int age; double height; char name[20];
    printf("\n=== Demo 2: scanf with return-value checking ===\n");
    /* %19s limits input to 19 chars + terminator: prevents overflow of name[20] */
    int n = scanf("%19s %d %lf", name, &age, &height);
    printf("scanf converted %d item(s): name=%s age=%d height=%.2f\n", n, name, age, height);
    flush_line();                       /* remove leftover newline before using fgets */
}

static void demo_fgets_puts(void)
{
    char line[40];
    printf("\n=== Demo 3: fgets and puts ===\n");
    if (fgets(line, sizeof line, stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';           /* strip trailing newline */
        puts("You typed a full line (spaces preserved):");
        puts(line);                                  /* puts adds its own newline */
    }
}

static void demo_getchar_putchar(void)
{
    printf("\n=== Demo 4: getchar and putchar ===\n");
    int c = getchar();                  /* int, not char: must hold EOF */
    printf("First char read: ");
    putchar(c);
    putchar('\n');
    flush_line();
}

static void demo_validation(void)
{
    int value;
    printf("\n=== Demo 5: input validation ===\n");
    for (int attempt = 1; attempt <= 3; attempt++) {
        if (read_int("Enter an integer: ", &value)) {
            printf("Accepted %d\n", value);
            return;
        }
        printf("Invalid input (attempt %d), try again.\n", attempt);
    }
    printf("Too many invalid attempts.\n");
}

int main(void)
{
    demo_printf();
    demo_scanf();
    demo_fgets_puts();
    demo_getchar_putchar();
    demo_validation();
    return 0;
}
