/*
 * Module 05: Operators                              (C17)
 * Demonstrates all operator families, precedence, associativity,
 * the ternary operator, sizeof, and bitwise basics.
 */
#include <stdio.h>

static void demo_arithmetic(void)
{
    int a = 17, b = 5;
    printf("=== Demo 1: arithmetic ===\n");
    printf("%d + %d = %d | - = %d | * = %d | / = %d | %% = %d\n", a, b, a + b, a - b, a * b, a / b, a % b);
    printf("-17 / 5 = %d, -17 %% 5 = %d (C99+: division truncates toward zero)\n", -17 / 5, -17 % 5);
    printf("17 / 5.0 = %.2f\n", a / 5.0);
    /* a / 0 is UNDEFINED behavior for integers; always check the divisor */
}

static void demo_relational_logical(void)
{
    int x = 7, y = 10;
    printf("\n=== Demo 2: relational and logical ===\n");
    printf("x<y:%d x>y:%d x==y:%d x!=y:%d x<=7:%d x>=8:%d\n", x < y, x > y, x == y, x != y, x <= 7, x >= 8);
    printf("(x>5 && y>5)=%d (x>8 || y>8)=%d !(x>5)=%d\n", x > 5 && y > 5, x > 8 || y > 8, !(x > 5));
    int calls = 0;
    if (x > 100 && ++calls) { }       /* short-circuit: ++calls never runs */
    printf("Short-circuit: calls = %d (right side skipped)\n", calls);
}

static void demo_assignment_incdec(void)
{
    int n = 10;
    printf("\n=== Demo 3: assignment and increment/decrement ===\n");
    n += 5; printf("n += 5  -> %d\n", n);
    n -= 3; printf("n -= 3  -> %d\n", n);
    n *= 2; printf("n *= 2  -> %d\n", n);
    n /= 4; printf("n /= 4  -> %d\n", n);
    n %= 4; printf("n %%= 4  -> %d\n", n);
    int i = 5;
    int post = i++;                   /* value used first, then incremented */
    int pre  = ++i;                   /* incremented first, then used */
    printf("post=%d pre=%d i=%d\n", post, pre, i);
    /* i = i++ + ++i;  <- UNDEFINED behavior (unsequenced modifications) */
}

static void demo_bitwise_intro(void)
{
    unsigned a = 12, b = 10;          /* 1100 and 1010 */
    printf("\n=== Demo 4: bitwise (introduction) ===\n");
    printf("12 & 10 = %u | 12 | 10 = %u | 12 ^ 10 = %u | ~12 (low byte) = %u\n", a & b, a | b, a ^ b, (~a) & 0xFFu);
    printf("1 << 4 = %u | 256 >> 2 = %u\n", 1u << 4, 256u >> 2);
}

static void demo_conditional_sizeof(void)
{
    int marks = 55;
    printf("\n=== Demo 5: conditional operator and sizeof ===\n");
    printf("marks=%d -> %s\n", marks, marks >= 50 ? "Pass" : "Fail");
    int a = 3, b = 9;
    int max = (a > b) ? a : b;
    printf("max(3,9) = %d\n", max);
    printf("sizeof(int)=%zu sizeof a=%zu (sizeof is an operator, not a function)\n", sizeof(int), sizeof a);
    int arr[10];
    printf("sizeof arr / sizeof arr[0] = %zu elements\n", sizeof arr / sizeof arr[0]);
}

static void demo_precedence_associativity(void)
{
    printf("\n=== Demo 6: precedence and associativity ===\n");
    printf("2 + 3 * 4     = %d  (* binds tighter than +)\n", 2 + 3 * 4);
    printf("(2 + 3) * 4   = %d  (parentheses override)\n", (2 + 3) * 4);
    printf("100 - 30 - 20 = %d  (left-to-right: (100-30)-20)\n", 100 - 30 - 20);
    int a, b, c;
    a = b = c = 9;                    /* assignment is right-to-left */
    printf("a=b=c=9 -> %d %d %d\n", a, b, c);
#if defined(__GNUC__)   /* GCC-specific pragma: we WANT to show the unparenthesized form */
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wparentheses"
#endif
    printf("1 + 2 << 3    = %d  (+ binds tighter than <<: (1+2)<<3)\n", 1 + 2 << 3);
    printf("5 > 3 > 1     = %d  (relational is left-assoc: (5>3)>1 is 1>1)\n", 5 > 3 > 1);
    printf("Advice: add parentheses whenever precedence is not obvious.\n");
}

int main(void)
{
    demo_arithmetic();
    demo_relational_logical();
    demo_assignment_incdec();
    demo_bitwise_intro();
    demo_conditional_sizeof();
    demo_precedence_associativity();
    return 0;
}
