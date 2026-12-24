/*
 * Module 14: Structures                             (C17)
 * Demonstrates: declaration, initialization, member access, arrays of
 * structs, nested structs, structs and functions, pointers and ->,
 * typedef, self-referential structs, padding and alignment.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

struct Point { int x, y; };                           /* declaration: defines a new type "struct Point" */

typedef struct {                                       /* typedef gives it a short name */
    char name[20];
    int  age;
    double gpa;
} Student;

typedef struct { struct Point top_left; int width, height; } Rect;      /* nested structure */

typedef struct Node { int value; struct Node *next; } Node;              /* self-referential */

static void print_student(const Student *s)            /* pass by pointer: no big copy, const = read-only */
{
    printf("%-8s age=%d gpa=%.2f\n", s->name, s->age, s->gpa);
}
static Student make_student(const char *name, int age, double gpa)       /* returning a struct by value is fine */
{
    Student s = {{0}, age, gpa};
    snprintf(s.name, sizeof s.name, "%s", name);
    return s;
}
static void birthday(Student *s) { s->age++; }                           /* modifies the caller's struct */
static int area(Rect r) { return r.width * r.height; }                   /* by value: a copy is made */

struct Padded   { char a; int b; char c; };           /* wastes bytes on most ABIs */
struct Reordered{ int b; char a; char c; };           /* largest member first = smaller */

int main(void)
{
    printf("=== declaration, initialization, access ===\n");
    struct Point p1 = {3, 4};
    struct Point p2 = {.y = 9, .x = 1};               /* designated initializers (C99) */
    p1.x += 10;
    struct Point p3 = p1;                              /* structs CAN be assigned (member-wise copy) */
    printf("p1=(%d,%d) p2=(%d,%d) p3 copy=(%d,%d)\n", p1.x, p1.y, p2.x, p2.y, p3.x, p3.y);

    printf("\n=== array of structures ===\n");
    Student class_list[3] = {make_student("Ada", 20, 3.9), make_student("Linus", 22, 3.4), make_student("Grace", 21, 3.8)};
    double sum = 0;
    for (size_t i = 0; i < 3; i++) { print_student(&class_list[i]); sum += class_list[i].gpa; }
    printf("average gpa = %.2f\n", sum / 3);

    printf("\n=== pointers to structures and -> ===\n");
    Student *ps = &class_list[1];
    birthday(ps);
    printf("(*ps).age=%d and ps->age=%d are the same thing (-> is shorthand)\n", (*ps).age, ps->age);

    printf("\n=== nested structures ===\n");
    Rect r = {{0, 0}, 8, 5};
    printf("rect at (%d,%d) size %dx%d area=%d\n", r.top_left.x, r.top_left.y, r.width, r.height, area(r));

    printf("\n=== self-referential structure (linked list of 3 nodes) ===\n");
    Node *head = NULL;
    for (int v = 3; v >= 1; v--) {
        Node *n = malloc(sizeof *n);
        if (!n) return 1;
        n->value = v; n->next = head; head = n;
    }
    for (Node *c = head; c; c = c->next) printf("%d -> ", c->value);
    printf("NULL\n");
    while (head) { Node *t = head->next; free(head); head = t; }

    printf("\n=== padding and alignment (implementation-defined) ===\n");
    printf("sizeof(struct Padded)=%zu  sizeof(struct Reordered)=%zu\n", sizeof(struct Padded), sizeof(struct Reordered));
    printf("offsetof(Padded,a)=%zu b=%zu c=%zu (padding inserted so b is aligned)\n",
           offsetof(struct Padded, a), offsetof(struct Padded, b), offsetof(struct Padded, c));
    printf("Never write a struct to a file or network with fwrite and expect another system to read it: padding and endianness differ.\n");
    return 0;
}
