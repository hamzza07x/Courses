/* Number Guessing Game (Beginner project). C17.
 * Usage: ./number_guessing_game [secret]   (secret is optional and mainly for testing) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>

#define LOW 1
#define HIGH 100
#define MAX_TRIES 7

static int read_guess(int *out)
{
    char buf[32], *end;
    if (!fgets(buf, sizeof buf, stdin)) return -1;           /* EOF */
    errno = 0;
    long v = strtol(buf, &end, 10);
    if (end == buf || (*end != '\n' && *end != '\0') || errno == ERANGE) return 0;
    if (v < LOW || v > HIGH) return 0;
    *out = (int)v;
    return 1;
}

int main(int argc, char *argv[])
{
    int secret;
    if (argc > 1) secret = atoi(argv[1]);
    else { srand((unsigned)time(NULL)); secret = LOW + rand() % (HIGH - LOW + 1); }
    if (secret < LOW || secret > HIGH) { fprintf(stderr, "secret must be %d..%d\n", LOW, HIGH); return 1; }

    printf("I'm thinking of a number between %d and %d. You have %d tries.\n", LOW, HIGH, MAX_TRIES);
    int tries = 0;
    while (tries < MAX_TRIES) {
        int guess;
        printf("Guess #%d: ", tries + 1);
        int st = read_guess(&guess);
        if (st < 0) { printf("\nInput ended. The number was %d.\n", secret); return 0; }
        if (st == 0) { printf("Please enter a whole number from %d to %d.\n", LOW, HIGH); continue; }  /* invalid: no try used */
        tries++;
        if (guess == secret) { printf("Correct! You needed %d %s.\n", tries, tries == 1 ? "try" : "tries"); return 0; }
        printf("%s\n", guess < secret ? "Too low." : "Too high.");
    }
    printf("Out of tries. The number was %d.\n", secret);
    return 0;
}
