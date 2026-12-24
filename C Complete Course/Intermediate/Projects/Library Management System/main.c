/* Library Management System (Intermediate project). C17.
 * Books can be added, searched, issued to a member and returned. Persisted to a text file.
 * Usage: ./library_management_system [datafile]  (default: library.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BOOKS 100
#define TITLE 48
#define MEMBER 24

typedef struct { int id; char title[TITLE]; char author[TITLE]; int issued; char member[MEMBER]; } Book;
static Book books[MAX_BOOKS];
static int nbooks = 0;

static int get_line(const char *p, char *b, size_t n) { printf("%s", p); if (!fgets(b, (int)n, stdin)) return 0; b[strcspn(b, "\n")] = '\0'; return 1; }
static int get_int(const char *p, int *out)
{
    char b[24], *e; if (!get_line(p, b, sizeof b)) return 0;
    long v = strtol(b, &e, 10); if (e == b || *e || v < 1 || v > 1000000) return 0;
    *out = (int)v; return 1;
}
static Book *find_id(int id) { for (int i = 0; i < nbooks; i++) if (books[i].id == id) return &books[i]; return NULL; }
static int contains_nocase(const char *hay, const char *needle)
{
    size_t hn = strlen(hay), nn = strlen(needle);
    if (!nn) return 0;
    for (size_t i = 0; i + nn <= hn; i++) { size_t j = 0; while (j < nn && tolower((unsigned char)hay[i + j]) == tolower((unsigned char)needle[j])) j++; if (j == nn) return 1; }
    return 0;
}
static void print_book(const Book *b) { printf("#%-4d %-28s %-18s %s%s%s\n", b->id, b->title, b->author, b->issued ? "ISSUED to " : "available", b->issued ? b->member : "", ""); }

static void add_book(void)
{
    if (nbooks == MAX_BOOKS) { puts("Library full."); return; }
    Book b = {0};
    if (!get_int("Book ID: ", &b.id) || find_id(b.id)) { puts("Invalid or duplicate ID."); return; }
    if (!get_line("Title: ", b.title, TITLE) || !b.title[0] || strchr(b.title, '|')) { puts("Invalid title."); return; }
    if (!get_line("Author: ", b.author, TITLE) || !b.author[0] || strchr(b.author, '|')) { puts("Invalid author."); return; }
    books[nbooks++] = b; puts("Book added.");
}
static void list_books(void) { if (!nbooks) puts("(empty)"); for (int i = 0; i < nbooks; i++) print_book(&books[i]); }
static void search(void)
{
    char q[TITLE]; int hits = 0;
    if (!get_line("Search title/author: ", q, sizeof q)) return;
    for (int i = 0; i < nbooks; i++) if (contains_nocase(books[i].title, q) || contains_nocase(books[i].author, q)) { print_book(&books[i]); hits++; }
    if (!hits) puts("No matches.");
}
static void issue(void)
{
    int id; char m[MEMBER];
    if (!get_int("Book ID: ", &id)) { puts("Invalid ID."); return; }
    Book *b = find_id(id);
    if (!b) { puts("No such book."); return; }
    if (b->issued) { printf("Already issued to %s.\n", b->member); return; }
    if (!get_line("Member name: ", m, sizeof m) || !m[0] || strchr(m, '|')) { puts("Invalid member."); return; }
    b->issued = 1; snprintf(b->member, MEMBER, "%s", m); puts("Issued.");
}
static void return_book(void)
{
    int id;
    if (!get_int("Book ID: ", &id)) { puts("Invalid ID."); return; }
    Book *b = find_id(id);
    if (!b || !b->issued) { puts("That book is not currently issued."); return; }
    b->issued = 0; b->member[0] = '\0'; puts("Returned.");
}
static void load(const char *path)
{
    FILE *fp = fopen(path, "r"); char line[200];
    if (!fp) return;
    while (nbooks < MAX_BOOKS && fgets(line, sizeof line, fp)) {
        Book b = {0}; char m[MEMBER] = "";
        int n = sscanf(line, "%d|%47[^|]|%47[^|]|%d|%23[^\n]", &b.id, b.title, b.author, &b.issued, m);
        if (n >= 4) { snprintf(b.member, MEMBER, "%s", m); books[nbooks++] = b; }
    }
    fclose(fp);
}
static int save(const char *path)
{
    FILE *fp = fopen(path, "w"); if (!fp) { perror(path); return 0; }
    for (int i = 0; i < nbooks; i++) fprintf(fp, "%d|%s|%s|%d|%s\n", books[i].id, books[i].title, books[i].author, books[i].issued, books[i].member);
    return fclose(fp) == 0;
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "library.txt";
    load(path);
    printf("Library opened: %d book(s) loaded.\n", nbooks);
    char c[8];
    for (;;) {
        puts("\n1 Add  2 List  3 Search  4 Issue  5 Return  0 Save & Exit");
        if (!get_line("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': add_book(); break; case '2': list_books(); break; case '3': search(); break;
        case '4': issue(); break;    case '5': return_book(); break;
        case '0': puts(save(path) ? "Saved. Bye." : "Save failed."); return 0;
        default: puts("Unknown choice.");
        }
    }
    save(path);
    return 0;
}
