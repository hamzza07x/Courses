/*
 * Module 18: File Handling                          (C17)
 * Creates temporary files in the current directory and removes them at the
 * end. Demonstrates text and binary I/O, random access, error handling,
 * and file management (rename/remove).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define TEXT_FILE   "demo_text.txt"
#define BIN_FILE    "demo_data.bin"
#define RENAMED     "demo_renamed.txt"

typedef struct { int id; char name[16]; double score; } Record;

static void demo_text_write_read(void)
{
    printf("=== text files: fopen, fprintf, fputs, fputc, fclose ===\n");
    FILE *fp = fopen(TEXT_FILE, "w");                   /* "w" truncates/creates */
    if (!fp) { perror("fopen"); exit(EXIT_FAILURE); }
    fprintf(fp, "Alice %d %.1f\n", 30, 88.5);
    fputs("second line\n", fp);
    fputc('Z', fp); fputc('\n', fp);
    if (fclose(fp) != 0) { perror("fclose"); exit(EXIT_FAILURE); }   /* fclose can fail (flush errors!) */

    fp = fopen(TEXT_FILE, "r");
    if (!fp) { perror("fopen"); exit(EXIT_FAILURE); }
    char name[20]; int age; double score;
    if (fscanf(fp, "%19s %d %lf", name, &age, &score) == 3) printf("fscanf: name=%s age=%d score=%.1f\n", name, age, score);
    int c; while ((c = fgetc(fp)) != '\n' && c != EOF) { }          /* finish the first line */
    char line[64];
    while (fgets(line, sizeof line, fp) != NULL) { line[strcspn(line, "\n")] = '\0'; printf("fgets line: \"%s\"\n", line); }
    printf("feof=%d ferror=%d (EOF reached after a failed read, not before)\n", feof(fp) != 0, ferror(fp) != 0);
    fclose(fp);
}

static void demo_append(void)
{
    printf("\n=== append mode ===\n");
    FILE *fp = fopen(TEXT_FILE, "a");
    if (!fp) { perror("fopen"); return; }
    fprintf(fp, "appended line\n");
    fclose(fp);
    fp = fopen(TEXT_FILE, "r");
    if (!fp) return;
    int lines = 0, c;
    while ((c = fgetc(fp)) != EOF) if (c == '\n') lines++;
    printf("the file now has %d lines\n", lines);
    fclose(fp);
}

static void demo_binary_random_access(void)
{
    printf("\n=== binary files: fwrite, fread, fseek, ftell, rewind ===\n");
    Record recs[3] = {{1, "ada", 91.0}, {2, "grace", 95.5}, {3, "linus", 82.25}};
    FILE *fp = fopen(BIN_FILE, "wb");
    if (!fp) { perror("fopen"); return; }
    size_t w = fwrite(recs, sizeof recs[0], 3, fp);
    fclose(fp);
    printf("wrote %zu records of %zu bytes each (same-machine format only: padding/endianness)\n", w, sizeof(Record));

    fp = fopen(BIN_FILE, "rb");
    if (!fp) { perror("fopen"); return; }
    Record r;
    fseek(fp, (long)(1 * sizeof(Record)), SEEK_SET);        /* jump straight to record #1 (second) */
    if (fread(&r, sizeof r, 1, fp) == 1) printf("random access: record 1 = %d %s %.2f, ftell=%ld\n", r.id, r.name, r.score, ftell(fp));
    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    printf("file size via fseek/ftell = %ld bytes = %ld records\n", size, size / (long)sizeof(Record));
    rewind(fp);                                              /* back to the start and clears error flags */
    size_t n = 0; while (fread(&r, sizeof r, 1, fp) == 1) n++;
    printf("rewind + loop read %zu records\n", n);
    fclose(fp);
}

static void demo_errors_and_management(void)
{
    printf("\n=== error handling and file management ===\n");
    FILE *fp = fopen("no_such_directory/missing.txt", "r");
    if (fp == NULL) printf("fopen failed: errno=%d (%s)\n", errno, strerror(errno));
    if (rename(TEXT_FILE, RENAMED) == 0) printf("renamed %s -> %s\n", TEXT_FILE, RENAMED);
    if (remove(RENAMED) == 0)            printf("removed %s\n", RENAMED);
    if (remove(BIN_FILE) == 0)           printf("removed %s\n", BIN_FILE);
    if (remove(BIN_FILE) != 0)           printf("second remove fails as expected: %s\n", strerror(errno));
    printf("modes: r w a (text), r+ w+ a+ (update), b suffix for binary; 'x' (C11) = exclusive create\n");
}

int main(void)
{
    demo_text_write_read();
    demo_append();
    demo_binary_random_access();
    demo_errors_and_management();
    return 0;
}
