/* File-Based Employee Database (Intermediate project). C17.
 * Fixed-size binary records in one file => random access with fseek (update/delete in place).
 * Record layout is written FIELD BY FIELD with explicit sizes, so the file does not depend on struct padding.
 * Usage: ./file_based_employee_database [datafile] (default employees.dat) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define NAME_LEN 24
#define REC_SIZE (4 + 1 + NAME_LEN + 8)         /* id(4) active(1) name(24) salary(8) */

typedef struct { int32_t id; uint8_t active; char name[NAME_LEN]; double salary; } Employee;

static int line_in(const char *p, char *b, size_t n) { printf("%s", p); if (!fgets(b, (int)n, stdin)) return 0; b[strcspn(b, "\n")] = '\0'; return 1; }
static int num_in(const char *p, double lo, double hi, double *out) { char b[32], *e; if (!line_in(p, b, sizeof b)) return 0; double v = strtod(b, &e); if (e == b || *e || v < lo || v > hi) return 0; *out = v; return 1; }

static int write_rec(FILE *fp, long index, const Employee *e)
{
    unsigned char buf[REC_SIZE] = {0};
    for (int i = 0; i < 4; i++) buf[i] = (unsigned char)((uint32_t)e->id >> (8 * i));    /* little-endian id, explicit */
    buf[4] = e->active;
    memcpy(buf + 5, e->name, NAME_LEN);
    memcpy(buf + 5 + NAME_LEN, &e->salary, 8);                                          /* assumes IEEE-754 double; documented limit */
    if (fseek(fp, index * REC_SIZE, SEEK_SET) != 0) return 0;
    return fwrite(buf, REC_SIZE, 1, fp) == 1 && fflush(fp) == 0;
}
static int read_rec(FILE *fp, long index, Employee *e)
{
    unsigned char buf[REC_SIZE];
    if (fseek(fp, index * REC_SIZE, SEEK_SET) != 0 || fread(buf, REC_SIZE, 1, fp) != 1) return 0;
    uint32_t id = 0; for (int i = 0; i < 4; i++) id |= (uint32_t)buf[i] << (8 * i);
    e->id = (int32_t)id; e->active = buf[4];
    memcpy(e->name, buf + 5, NAME_LEN); e->name[NAME_LEN - 1] = '\0';
    memcpy(&e->salary, buf + 5 + NAME_LEN, 8);
    return 1;
}
static long record_count(FILE *fp) { if (fseek(fp, 0, SEEK_END) != 0) return -1; long sz = ftell(fp); return sz < 0 ? -1 : sz / REC_SIZE; }
static long find_id(FILE *fp, int id, Employee *out)
{
    long n = record_count(fp);
    for (long i = 0; i < n; i++) if (read_rec(fp, i, out) && out->active && out->id == id) return i;
    return -1;
}

static void add(FILE *fp)
{
    Employee e = {0}, tmp; double id, sal;
    if (!num_in("Employee ID: ", 1, 99999999, &id) || id != (int)id) { puts("Invalid ID."); return; }
    if (find_id(fp, (int)id, &tmp) >= 0) { puts("ID already exists."); return; }
    if (!line_in("Name: ", e.name, sizeof e.name) || !e.name[0]) { puts("Invalid name."); return; }
    if (!num_in("Salary: ", 0, 1e9, &sal)) { puts("Invalid salary."); return; }
    e.id = (int32_t)id; e.active = 1; e.salary = sal;
    long n = record_count(fp);
    puts(n >= 0 && write_rec(fp, n, &e) ? "Added." : "Write failed.");
}
static void show_all(FILE *fp)
{
    long n = record_count(fp); Employee e; int shown = 0;
    printf("%-10s %-24s %12s\n", "ID", "Name", "Salary");
    for (long i = 0; i < n; i++) if (read_rec(fp, i, &e) && e.active) { printf("%-10d %-24s %12.2f\n", e.id, e.name, e.salary); shown++; }
    if (!shown) puts("(no active records)");
}
static void update_salary(FILE *fp)
{
    double id, sal; Employee e;
    if (!num_in("ID: ", 1, 99999999, &id)) { puts("Invalid."); return; }
    long i = find_id(fp, (int)id, &e); if (i < 0) { puts("Not found."); return; }
    if (!num_in("New salary: ", 0, 1e9, &sal)) { puts("Invalid salary."); return; }
    e.salary = sal; puts(write_rec(fp, i, &e) ? "Updated in place." : "Write failed.");
}
static void remove_emp(FILE *fp)
{
    double id; Employee e;
    if (!num_in("ID: ", 1, 99999999, &id)) { puts("Invalid."); return; }
    long i = find_id(fp, (int)id, &e); if (i < 0) { puts("Not found."); return; }
    e.active = 0;                                     /* soft delete: mark inactive; record slot stays */
    puts(write_rec(fp, i, &e) ? "Deleted (marked inactive)." : "Write failed.");
}
static void stats(FILE *fp)
{
    long n = record_count(fp); Employee e; double sum = 0, mx = 0; int cnt = 0;
    for (long i = 0; i < n; i++) if (read_rec(fp, i, &e) && e.active) { sum += e.salary; if (e.salary > mx) mx = e.salary; cnt++; }
    if (cnt) printf("Active employees: %d, payroll %.2f, average %.2f, highest %.2f; file holds %ld slots of %d bytes\n", cnt, sum, sum / cnt, mx, n, REC_SIZE);
    else puts("No active employees.");
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "employees.dat";
    FILE *fp = fopen(path, "r+b");
    if (!fp) fp = fopen(path, "w+b");                 /* create if missing */
    if (!fp) { perror(path); return 1; }
    char c[8];
    for (;;) {
        puts("\n1 Add  2 List  3 Update salary  4 Delete  5 Statistics  0 Exit");
        if (!line_in("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': add(fp); break; case '2': show_all(fp); break; case '3': update_salary(fp); break;
        case '4': remove_emp(fp); break; case '5': stats(fp); break;
        case '0': fclose(fp); puts("Closed."); return 0;
        default: puts("Unknown choice.");
        }
    }
    fclose(fp);
    return 0;
}
