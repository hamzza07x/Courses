/*
 * Module 16: Storage Classes and Scope             (C17)
 * Two files: this one + storage_classes_other.c (shows EXTERNAL linkage and
 * INTERNAL linkage across translation units).
 * Build: gcc -std=c17 -Wall -Wextra -Wpedantic storage_classes_and_scope.c storage_classes_other.c -o storage
 */
#include <stdio.h>
#include "storage_classes.h"

int shared_counter = 10;                     /* external linkage: other files can use it (extern) */
static int file_private = 1;                 /* internal linkage: file scope, invisible elsewhere */

static void demo_automatic(void)
{
    auto_unused_note();
    int a = 5;                               /* 'auto' is the default for locals (and rarely written) */
    printf("automatic local a=%d (new object each call, uninitialized unless set)\n", a);
}

static int next_id(void)
{
    static int id = 100;                     /* static local: initialized ONCE, lives for the whole program */
    return ++id;
}

static void demo_register(void)
{
    register int fast = 0;                   /* hint only; modern compilers ignore it. Cannot take &fast. */
    for (int i = 0; i < 5; i++) fast += i;
    printf("register hint value=%d (you cannot write &fast: that is the only real language effect)\n", fast);
}

static void demo_scope(void)
{
    int x = 1;                               /* block scope */
    printf("outer x=%d\n", x);
    {
        int x = 2;                           /* inner block shadows outer */
        printf("inner x=%d (shadows outer)\n", x);
        for (int i = 0; i < 1; i++) printf("loop variable i has block scope of the for statement: i=%d\n", i);
    }
    printf("outer x again=%d\n", x);
    goto done;                               /* labels have FUNCTION scope: visible anywhere in the function */
done:
    printf("label 'done' reached (function scope)\n");
}

int main(void)
{
    printf("=== automatic and register ===\n");
    demo_automatic(); demo_automatic(); demo_register();
    printf("\n=== static local ===\n");
    int id1 = next_id(), id2 = next_id(), id3 = next_id();   /* separate declarators are sequenced; printf argument order is NOT */
    printf("next_id: %d %d %d\n", id1, id2, id3);
    printf("\n=== external linkage (shared across files) ===\n");
    printf("shared_counter before=%d\n", shared_counter);
    bump_counter(); bump_counter();                       /* defined in the other file, modifies our global via extern */
    printf("after two bump_counter() calls from the other file: %d\n", shared_counter);
    printf("\n=== internal linkage ===\n");
    printf("file_private=%d here; the other file has its OWN 'file_private' = %d (separate objects)\n", file_private, other_file_private_value());
    printf("\n=== scope ===\n");
    demo_scope();
    printf("\n=== lifetime summary ===\n");
    printf("automatic: block | static & extern: whole program | allocated: malloc..free | thread-local: per thread\n");
    return 0;
}
