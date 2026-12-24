/* Contact Management System (Intermediate project). C17.
 * Dynamic array of contacts with add/search/edit/delete/sort and CSV-like persistence.
 * Usage: ./contact_management_system [datafile] (default contacts.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct { char name[32]; char phone[20]; char email[40]; } Contact;
typedef struct { Contact *v; size_t n, cap; } Book;

static int line_in(const char *p, char *b, size_t n) { printf("%s", p); if (!fgets(b, (int)n, stdin)) return 0; b[strcspn(b, "\n")] = '\0'; return 1; }
static int valid_phone(const char *s) { size_t d = 0; if (!*s) return 0; for (; *s; s++) { if (isdigit((unsigned char)*s)) d++; else if (!strchr("+- ()", *s)) return 0; } return d >= 7 && d <= 15; }
static int valid_email(const char *s) { const char *at = strchr(s, '@'); return at && at != s && strchr(at, '.') && !strchr(at + 1, '@') && !strchr(s, ' '); }
static int clean_field(const char *s) { return *s && !strchr(s, '|'); }
static int ci_cmp(const char *a, const char *b) { while (*a && tolower((unsigned char)*a) == tolower((unsigned char)*b)) { a++; b++; } return tolower((unsigned char)*a) - tolower((unsigned char)*b); }
static int cmp_name(const void *a, const void *b) { return ci_cmp(((const Contact *)a)->name, ((const Contact *)b)->name); }

static int push(Book *b, Contact c)
{
    if (b->n == b->cap) { size_t nc = b->cap ? b->cap * 2 : 4; Contact *t = realloc(b->v, nc * sizeof *t); if (!t) return 0; b->v = t; b->cap = nc; }
    b->v[b->n++] = c; return 1;
}
static long find_name(const Book *b, const char *name) { for (size_t i = 0; i < b->n; i++) if (ci_cmp(b->v[i].name, name) == 0) return (long)i; return -1; }

static void add(Book *b)
{
    Contact c = {{0}, {0}, {0}};
    if (!line_in("Name: ", c.name, sizeof c.name) || !clean_field(c.name)) { puts("Invalid name."); return; }
    if (find_name(b, c.name) >= 0) { puts("A contact with that name exists."); return; }
    if (!line_in("Phone: ", c.phone, sizeof c.phone) || !valid_phone(c.phone)) { puts("Invalid phone (7-15 digits, may include + - ( ) )."); return; }
    if (!line_in("Email: ", c.email, sizeof c.email) || !valid_email(c.email)) { puts("Invalid email."); return; }
    puts(push(b, c) ? "Contact added." : "Out of memory.");
}
static void show(const Book *b)
{
    if (!b->n) { puts("(no contacts)"); return; }
    for (size_t i = 0; i < b->n; i++) printf("%-16s %-16s %s\n", b->v[i].name, b->v[i].phone, b->v[i].email);
}
static void search(const Book *b)
{
    char q[32]; int hits = 0;
    if (!line_in("Search text: ", q, sizeof q) || !*q) return;
    for (size_t i = 0; i < b->n; i++) {
        char low[32], lq[32]; size_t k;
        for (k = 0; b->v[i].name[k]; k++) { low[k] = (char)tolower((unsigned char)b->v[i].name[k]); }
        low[k] = '\0';
        for (k = 0; q[k]; k++) { lq[k] = (char)tolower((unsigned char)q[k]); }
        lq[k] = '\0';
        if (strstr(low, lq)) { printf("%-16s %-16s %s\n", b->v[i].name, b->v[i].phone, b->v[i].email); hits++; }
    }
    if (!hits) puts("No match.");
}
static void edit_phone(Book *b)
{
    char n[32], p[20];
    if (!line_in("Name of contact: ", n, sizeof n)) return;
    long i = find_name(b, n); if (i < 0) { puts("Not found."); return; }
    if (!line_in("New phone: ", p, sizeof p) || !valid_phone(p)) { puts("Invalid phone."); return; }
    snprintf(b->v[i].phone, sizeof b->v[i].phone, "%s", p); puts("Updated.");
}
static void remove_contact(Book *b)
{
    char n[32];
    if (!line_in("Name to delete: ", n, sizeof n)) return;
    long i = find_name(b, n); if (i < 0) { puts("Not found."); return; }
    memmove(&b->v[i], &b->v[i + 1], (b->n - (size_t)i - 1) * sizeof *b->v); b->n--; puts("Deleted.");
}
static void load(Book *b, const char *path)
{
    FILE *fp = fopen(path, "r"); char line[160]; if (!fp) return;
    while (fgets(line, sizeof line, fp)) { Contact c; if (sscanf(line, "%31[^|]|%19[^|]|%39[^\n]", c.name, c.phone, c.email) == 3) push(b, c); }
    fclose(fp);
}
static int save(const Book *b, const char *path)
{
    FILE *fp = fopen(path, "w"); if (!fp) { perror(path); return 0; }
    for (size_t i = 0; i < b->n; i++) fprintf(fp, "%s|%s|%s\n", b->v[i].name, b->v[i].phone, b->v[i].email);
    return fclose(fp) == 0;
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "contacts.txt";
    Book b = {NULL, 0, 0};
    load(&b, path);
    printf("%zu contact(s) loaded.\n", b.n);
    char c[8];
    for (;;) {
        puts("\n1 Add  2 List(sorted)  3 Search  4 Edit phone  5 Delete  0 Save & Exit");
        if (!line_in("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': add(&b); break;
        case '2': qsort(b.v, b.n, sizeof *b.v, cmp_name); show(&b); break;
        case '3': search(&b); break; case '4': edit_phone(&b); break; case '5': remove_contact(&b); break;
        case '0': puts(save(&b, path) ? "Saved. Bye." : "Save failed."); free(b.v); return 0;
        default: puts("Unknown choice.");
        }
    }
    free(b.v);
    return 0;
}
