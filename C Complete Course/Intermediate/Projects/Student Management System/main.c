/* Student Management System with file storage (Intermediate project). C17.
 * Usage: ./student_management_system [datafile]   (default: students.txt)
 * Data format: one record per line  "id|name|marks". Text format = portable and human-readable. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_LEN 32

typedef struct { int id; char name[NAME_LEN]; double marks; } Student;
typedef struct { Student *items; size_t count, cap; } Roster;

static int read_line(const char *prompt, char *buf, size_t n)
{
    printf("%s", prompt);
    if (!fgets(buf, (int)n, stdin)) return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}
static int read_double(const char *prompt, double lo, double hi, double *out)
{
    char b[40], *e;
    if (!read_line(prompt, b, sizeof b)) return 0;
    double v = strtod(b, &e);
    if (e == b || *e != '\0' || v < lo || v > hi) return 0;
    *out = v; return 1;
}
static int roster_add(Roster *r, Student s)
{
    if (r->count == r->cap) {
        size_t nc = r->cap ? r->cap * 2 : 4;
        Student *t = realloc(r->items, nc * sizeof *t);
        if (!t) return 0;
        r->items = t; r->cap = nc;
    }
    r->items[r->count++] = s;
    return 1;
}
static Student *find(Roster *r, int id) { for (size_t i = 0; i < r->count; i++) if (r->items[i].id == id) return &r->items[i]; return NULL; }

static int load(Roster *r, const char *path)
{
    FILE *fp = fopen(path, "r");
    if (!fp) return 1;                                         /* no file yet is fine */
    char line[128];
    while (fgets(line, sizeof line, fp)) {
        Student s; char name[NAME_LEN];
        if (sscanf(line, "%d|%31[^|]|%lf", &s.id, name, &s.marks) == 3) { snprintf(s.name, NAME_LEN, "%s", name); if (!roster_add(r, s)) { fclose(fp); return 0; } }
    }
    fclose(fp);
    return 1;
}
static int save(const Roster *r, const char *path)
{
    FILE *fp = fopen(path, "w");
    if (!fp) { perror(path); return 0; }
    for (size_t i = 0; i < r->count; i++) fprintf(fp, "%d|%s|%.2f\n", r->items[i].id, r->items[i].name, r->items[i].marks);
    return fclose(fp) == 0;
}
static int by_marks_desc(const void *a, const void *b) { double x = ((const Student *)a)->marks, y = ((const Student *)b)->marks; return (x < y) - (x > y); }

static void list(Roster *r)
{
    if (!r->count) { puts("(no students)"); return; }
    Student *copy = malloc(r->count * sizeof *copy);
    if (!copy) return;
    memcpy(copy, r->items, r->count * sizeof *copy);
    qsort(copy, r->count, sizeof *copy, by_marks_desc);
    printf("%-5s %-20s %7s\n", "ID", "Name", "Marks");
    for (size_t i = 0; i < r->count; i++) printf("%-5d %-20s %7.2f\n", copy[i].id, copy[i].name, copy[i].marks);
    free(copy);
}
static void add(Roster *r)
{
    double id, m; Student s;
    if (!read_double("ID (1-99999): ", 1, 99999, &id)) { puts("Invalid ID."); return; }
    s.id = (int)id;
    if (find(r, s.id)) { puts("ID already exists."); return; }
    if (!read_line("Name: ", s.name, sizeof s.name) || !s.name[0] || strchr(s.name, '|')) { puts("Invalid name."); return; }
    if (!read_double("Marks (0-100): ", 0, 100, &m)) { puts("Invalid marks."); return; }
    s.marks = m;
    puts(roster_add(r, s) ? "Added." : "Out of memory.");
}
static void update(Roster *r)
{
    double id, m;
    if (!read_double("ID to update: ", 1, 99999, &id)) { puts("Invalid ID."); return; }
    Student *s = find(r, (int)id);
    if (!s) { puts("Not found."); return; }
    if (!read_double("New marks (0-100): ", 0, 100, &m)) { puts("Invalid marks."); return; }
    s->marks = m; puts("Updated.");
}
static void delete_student(Roster *r)
{
    double id;
    if (!read_double("ID to delete: ", 1, 99999, &id)) { puts("Invalid ID."); return; }
    Student *s = find(r, (int)id);
    if (!s) { puts("Not found."); return; }
    *s = r->items[--r->count];                                  /* swap-with-last removal: O(1), order not preserved */
    puts("Deleted.");
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "students.txt";
    Roster r = {NULL, 0, 0};
    if (!load(&r, path)) { fprintf(stderr, "failed to load %s\n", path); free(r.items); return 1; }
    printf("Loaded %zu student(s) from %s\n", r.count, path);
    char c[8];
    for (;;) {
        puts("\n1 Add  2 List  3 Update  4 Delete  5 Save  0 Save & Exit");
        if (!read_line("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': add(&r); break;
        case '2': list(&r); break;
        case '3': update(&r); break;
        case '4': delete_student(&r); break;
        case '5': puts(save(&r, path) ? "Saved." : "Save failed."); break;
        case '0': if (save(&r, path)) puts("Saved. Bye."); free(r.items); return 0;
        default: puts("Unknown choice.");
        }
    }
    free(r.items);
    return 0;
}
