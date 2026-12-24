/* Inventory Management System (Intermediate project). C17.
 * Items with SKU, name, quantity, unit price. Stock in/out, low-stock report, total value.
 * Usage: ./inventory_management_system [datafile] (default inventory.txt) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 200
#define LOW_STOCK 5

typedef struct { int sku; char name[32]; int qty; double price; } Item;
static Item inv[MAX_ITEMS];
static int n = 0;

static int line_in(const char *p, char *b, size_t sz) { printf("%s", p); if (!fgets(b, (int)sz, stdin)) return 0; b[strcspn(b, "\n")] = '\0'; return 1; }
static int num_in(const char *p, double lo, double hi, double *out)
{
    char b[32], *e; if (!line_in(p, b, sizeof b)) return 0;
    double v = strtod(b, &e); if (e == b || *e || v < lo || v > hi) return 0;
    *out = v; return 1;
}
static Item *find(int sku) { for (int i = 0; i < n; i++) if (inv[i].sku == sku) return &inv[i]; return NULL; }

static void add_item(void)
{
    double sku, q, p; Item it = {0};
    if (n == MAX_ITEMS) { puts("Inventory full."); return; }
    if (!num_in("SKU (1-999999): ", 1, 999999, &sku) || find((int)sku)) { puts("Invalid or duplicate SKU."); return; }
    if (!line_in("Name: ", it.name, sizeof it.name) || !it.name[0] || strchr(it.name, '|')) { puts("Invalid name."); return; }
    if (!num_in("Quantity: ", 0, 1000000, &q) || q != (int)q) { puts("Invalid quantity."); return; }
    if (!num_in("Unit price: ", 0, 1000000, &p)) { puts("Invalid price."); return; }
    it.sku = (int)sku; it.qty = (int)q; it.price = p; inv[n++] = it; puts("Item added.");
}
static void adjust(int sign)
{
    double sku, q; Item *it;
    if (!num_in("SKU: ", 1, 999999, &sku) || !(it = find((int)sku))) { puts("No such item."); return; }
    if (!num_in(sign > 0 ? "Quantity received: " : "Quantity sold: ", 1, 1000000, &q) || q != (int)q) { puts("Invalid quantity."); return; }
    if (sign < 0 && (int)q > it->qty) { printf("Only %d in stock.\n", it->qty); return; }
    it->qty += sign * (int)q; printf("%s now has %d in stock.\n", it->name, it->qty);
}
static void report(void)
{
    double total = 0;
    if (!n) { puts("(empty)"); return; }
    printf("%-7s %-20s %5s %10s %12s\n", "SKU", "Name", "Qty", "Price", "Value");
    for (int i = 0; i < n; i++) {
        double v = inv[i].qty * inv[i].price; total += v;
        printf("%-7d %-20s %5d %10.2f %12.2f%s\n", inv[i].sku, inv[i].name, inv[i].qty, inv[i].price, v, inv[i].qty <= LOW_STOCK ? "  LOW STOCK" : "");
    }
    printf("Total inventory value: %.2f\n", total);
}
static void load(const char *path)
{
    FILE *fp = fopen(path, "r"); char line[128]; if (!fp) return;
    while (n < MAX_ITEMS && fgets(line, sizeof line, fp)) { Item it; if (sscanf(line, "%d|%31[^|]|%d|%lf", &it.sku, it.name, &it.qty, &it.price) == 4) inv[n++] = it; }
    fclose(fp);
}
static int save(const char *path)
{
    FILE *fp = fopen(path, "w"); if (!fp) { perror(path); return 0; }
    for (int i = 0; i < n; i++) fprintf(fp, "%d|%s|%d|%.2f\n", inv[i].sku, inv[i].name, inv[i].qty, inv[i].price);
    return fclose(fp) == 0;
}

int main(int argc, char *argv[])
{
    const char *path = argc > 1 ? argv[1] : "inventory.txt";
    load(path); printf("%d item(s) loaded.\n", n);
    char c[8];
    for (;;) {
        puts("\n1 Add item  2 Receive stock  3 Sell stock  4 Report  0 Save & Exit");
        if (!line_in("Choice: ", c, sizeof c)) break;
        switch (c[0]) {
        case '1': add_item(); break; case '2': adjust(+1); break; case '3': adjust(-1); break; case '4': report(); break;
        case '0': puts(save(path) ? "Saved. Bye." : "Save failed."); return 0;
        default: puts("Unknown choice.");
        }
    }
    return 0;
}
