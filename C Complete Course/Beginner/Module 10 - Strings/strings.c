/*
 * Module 10: Strings                                (C17)
 * Demonstrates: char arrays, null terminator, reading/printing, traversal,
 * strlen/strcpy/strcat/strcmp/strchr/strstr (safe usage), arrays of strings.
 * Reads one line from stdin (sample input in the README).
 */
#include <stdio.h>
#include <string.h>
#include <ctype.h>

static void demo_declaration(void)
{
    char a[] = "Hello";                      /* array of 6 chars: 'H','e','l','l','o','\0' */
    char b[10] = "Hi";                       /* rest filled with '\0' */
    char c[] = {'C', '\0'};                  /* manual terminator */
    const char *lit = "literal";             /* points to read-only storage: never modify */
    printf("=== declaration ===\n");
    printf("a=\"%s\" sizeof=%zu strlen=%zu\n", a, sizeof a, strlen(a));
    printf("b=\"%s\" sizeof=%zu strlen=%zu\n", b, sizeof b, strlen(b));
    printf("c=\"%s\" lit=\"%s\" (strlen=%zu)\n", c, lit, strlen(lit));
    printf("the terminator '\\0' has value %d and is NOT counted by strlen\n", a[5]);
}

static void demo_input(void)
{
    char line[32];
    printf("\n=== reading (fgets) ===\n");
    if (fgets(line, sizeof line, stdin) == NULL) { printf("no input\n"); return; }
    size_t len = strcspn(line, "\n");
    line[len] = '\0';                        /* remove newline */
    printf("read: \"%s\" (%zu chars). scanf(\"%%s\") would stop at the first space.\n", line, len);
    int upper = 0, lower = 0, digit = 0, space = 0;
    for (size_t i = 0; line[i] != '\0'; i++) {       /* traversal until the terminator */
        unsigned char ch = (unsigned char)line[i];
        if (isupper(ch)) upper++; else if (islower(ch)) lower++;
        else if (isdigit(ch)) digit++; else if (isspace(ch)) space++;
    }
    printf("upper=%d lower=%d digits=%d spaces=%d\n", upper, lower, digit, space);
}

static void demo_library(void)
{
    char dest[32];
    printf("\n=== library functions (bounded use) ===\n");
    /* strcpy/strcat do not check sizes: check first, or use snprintf. */
    const char *first = "Hello", *second = ", World";
    if (strlen(first) + strlen(second) + 1 <= sizeof dest) {
        strcpy(dest, first);                 /* safe: size verified above */
        strcat(dest, second);
        printf("strcpy+strcat -> \"%s\"\n", dest);
    }
    int n = snprintf(dest, sizeof dest, "%s-%d", "id", 42);   /* safest formatter */
    printf("snprintf wrote \"%s\" (needed %d chars)\n", dest, n);
    printf("strcmp(apple,banana)=%s0, strcmp(pear,pear)=%d, strcmp(b,a)=%s0\n",
           strcmp("apple", "banana") < 0 ? "<" : ">=", strcmp("pear", "pear"), strcmp("b", "a") > 0 ? ">" : "<=");
    const char *text = "find the needle in the haystack";
    const char *p = strchr(text, 'n');
    printf("strchr first 'n' at index %td\n", p - text);
    const char *q = strstr(text, "needle");
    if (q) printf("strstr found \"needle\" at index %td, rest: \"%s\"\n", q - text, q);
    printf("strstr missing word returns %s\n", strstr(text, "pin") == NULL ? "NULL" : "non-NULL");
}

static void demo_manipulation(void)
{
    char s[] = "  C Programming  ";
    printf("\n=== manipulation ===\n");
    /* reverse in place */
    char w[] = "stressed";
    for (size_t i = 0, j = strlen(w) - 1; i < j; i++, j--) { char t = w[i]; w[i] = w[j]; w[j] = t; }
    printf("reversed 'stressed' -> %s\n", w);
    /* to upper case */
    for (size_t i = 0; s[i]; i++) s[i] = (char)toupper((unsigned char)s[i]);
    printf("upper: [%s]\n", s);
    /* palindrome check */
    const char *cand = "racecar";
    size_t n = strlen(cand); int pal = 1;
    for (size_t i = 0; i < n / 2; i++) if (cand[i] != cand[n - 1 - i]) pal = 0;
    printf("\"%s\" palindrome? %s\n", cand, pal ? "yes" : "no");
}

static void demo_string_arrays(void)
{
    const char *days[] = {"Mon", "Tue", "Wed"};          /* array of pointers to literals */
    char names[3][12] = {"Ada", "Grace", "Linus"};       /* 2-D char array: modifiable */
    printf("\n=== arrays of strings ===\n");
    for (size_t i = 0; i < sizeof days / sizeof days[0]; i++) printf("%s ", days[i]);
    printf("\n");
    names[0][0] = 'E';                                   /* legal: this is our own storage */
    for (int i = 0; i < 3; i++) printf("%s%s", names[i], i < 2 ? ", " : "\n");
    const char *lookup[] = {"zero", "one", "two"};
    printf("lookup[2] = %s\n", lookup[2]);
}

int main(void)
{
    demo_declaration();
    demo_input();
    demo_library();
    demo_manipulation();
    demo_string_arrays();
    return 0;
}
