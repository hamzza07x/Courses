/*
 * Module 26: Multithreading and Concurrency          (C17 + POSIX threads)
 * PLATFORM: Linux / macOS / WSL (pthreads). Windows needs a pthreads layer (MSYS2/MinGW-w64 winpthreads works) or Win32 threads.
 * Build: gcc -std=c17 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Wpedantic multithreading_and_concurrency.c -o conc -pthread
 * Race detection: gcc -std=c17 -g -fsanitize=thread ... (ThreadSanitizer)
 * Every demo is written so its printed result is deterministic.
 */
#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdatomic.h>
#include <unistd.h>
#include <time.h>

static void die(const char *w, int rc) { fprintf(stderr, "%s failed: %d\n", w, rc); exit(EXIT_FAILURE); }
#define TRY(call) do { int rc_ = (call); if (rc_ != 0) die(#call, rc_); } while (0)

/* ===== 1. concurrency vs parallelism, thread lifecycle ===================== */
static void *square_thread(void *arg) { long n = (long)(size_t)arg; return (void *)(size_t)(n * n); }
static void *detached_thread(void *arg) { atomic_int *flag = arg; atomic_store(flag, 1); return NULL; }
static _Thread_local int tls_value = 0;                         /* each thread has its own copy */
static void *tls_thread(void *arg) { (void)arg; tls_value = 99; return NULL; }

static void demo_lifecycle(void)
{
    printf("=== concurrent vs parallel, thread lifecycle ===\n");
    printf("concurrent = tasks overlap in time (possibly on 1 core, interleaved); parallel = tasks run at the same instant on several cores. CPUs online: %s.\n", sysconf(_SC_NPROCESSORS_ONLN) >= 1 ? ">= 1" : "?");
    pthread_t t; void *result;
    TRY(pthread_create(&t, NULL, square_thread, (void *)(size_t)12));      /* new -> runnable -> running ... */
    TRY(pthread_join(t, &result));                                          /* ... -> terminated; join collects the result */
    printf("joinable thread returned %zu (12*12); lifecycle: created -> ready -> running <-> blocked -> terminated -> joined/detached\n", (size_t)result);
    atomic_int flag = 0; pthread_attr_t attr; TRY(pthread_attr_init(&attr)); TRY(pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_DETACHED));
    TRY(pthread_create(&t, &attr, detached_thread, &flag)); pthread_attr_destroy(&attr);
    while (!atomic_load(&flag)) { struct timespec ts = {0, 1000000}; nanosleep(&ts, NULL); }
    printf("detached thread set the flag (cannot be joined; its resources are freed automatically)\n");
    TRY(pthread_create(&t, NULL, tls_thread, NULL)); TRY(pthread_join(t, NULL));
    printf("_Thread_local: main's copy is still %d after the thread set its own to 99\n", tls_value);
}

/* ===== 2. critical section, mutex, data race, thread safety ================ */
typedef struct { pthread_mutex_t m; long value; } SafeCounter;          /* thread-safe by encapsulating the lock with the data */
static void sc_add(SafeCounter *c, long d) { pthread_mutex_lock(&c->m); c->value += d; pthread_mutex_unlock(&c->m); }
static void *add_many(void *arg) { SafeCounter *c = arg; for (int i = 0; i < 50000; i++) sc_add(c, 1); return NULL; }
static atomic_long fast_counter;
static void *atomic_many(void *arg) { (void)arg; for (int i = 0; i < 50000; i++) atomic_fetch_add_explicit(&fast_counter, 1, memory_order_relaxed); return NULL; }

static void demo_mutex(void)
{
    printf("\n=== critical sections, mutex locking, data races ===\n");
    SafeCounter c = {PTHREAD_MUTEX_INITIALIZER, 0}; pthread_t t[4];
    for (int i = 0; i < 4; i++) TRY(pthread_create(&t[i], NULL, add_many, &c));
    for (int i = 0; i < 4; i++) TRY(pthread_join(t[i], NULL));
    printf("mutex-protected critical section: 4 threads x 50000 = %ld\n", c.value);
    for (int i = 0; i < 4; i++) TRY(pthread_create(&t[i], NULL, atomic_many, NULL));
    for (int i = 0; i < 4; i++) TRY(pthread_join(t[i], NULL));
    printf("atomic counter (no lock, relaxed ordering is enough for a pure counter): %ld\n", (long)atomic_load(&fast_counter));
    printf("a DATA RACE = two threads access one object, at least one writes, no synchronization: undefined behavior in C11, not just 'wrong counts'.\n");
    printf("thread-safe means correct under concurrent calls: avoid hidden static state (strtok -> strtok_r, localtime -> localtime_r), protect shared data.\n");
}

/* ===== 3. read-write lock, readers-writers problem ========================= */
static pthread_rwlock_t rw = PTHREAD_RWLOCK_INITIALIZER;
static int shared_value = 0;
static atomic_int max_readers, active_readers, bad_reads;
static void *reader(void *arg)
{
    (void)arg;
    for (int i = 0; i < 2000; i++) {
        pthread_rwlock_rdlock(&rw);
        int now = atomic_fetch_add(&active_readers, 1) + 1;
        int prev = atomic_load(&max_readers); while (now > prev && !atomic_compare_exchange_weak(&max_readers, &prev, now)) { }
        if (shared_value % 2 != 0) atomic_fetch_add(&bad_reads, 1);        /* writers keep the value even outside the lock */
        atomic_fetch_sub(&active_readers, 1);
        pthread_rwlock_unlock(&rw);
    }
    return NULL;
}
static void *writer(void *arg)
{
    (void)arg;
    for (int i = 0; i < 2000; i++) { pthread_rwlock_wrlock(&rw); shared_value++; shared_value++; pthread_rwlock_unlock(&rw); }   /* odd in the middle, even when unlocked */
    return NULL;
}
static void demo_rwlock(void)
{
    printf("\n=== read-write lock / readers-writers problem ===\n");
    pthread_t r[3], w;
    TRY(pthread_create(&w, NULL, writer, NULL));
    for (int i = 0; i < 3; i++) TRY(pthread_create(&r[i], NULL, reader, NULL));
    TRY(pthread_join(w, NULL)); for (int i = 0; i < 3; i++) TRY(pthread_join(r[i], NULL));
    printf("writer made %d increments; readers saw an inconsistent (odd) value %d times (must be 0: writers are exclusive)\n", shared_value, atomic_load(&bad_reads));
    printf("rwlock: many readers OR one writer. Policy matters: reader-preference can starve writers, writer-preference can starve readers.\n");
}

/* ===== 4. semaphore limiting concurrency ================================== */
static sem_t slots; static atomic_int inside, max_inside;
static void *limited(void *arg)
{
    (void)arg; sem_wait(&slots);
    int now = atomic_fetch_add(&inside, 1) + 1;
    int prev = atomic_load(&max_inside); while (now > prev && !atomic_compare_exchange_weak(&max_inside, &prev, now)) { }
    struct timespec ts = {0, 2000000}; nanosleep(&ts, NULL);
    atomic_fetch_sub(&inside, 1); sem_post(&slots); return NULL;
}
static void demo_semaphore(void)
{
    printf("\n=== counting semaphore (pool of 2 slots, 6 threads) ===\n");
    pthread_t t[6]; sem_init(&slots, 0, 2);
    for (int i = 0; i < 6; i++) TRY(pthread_create(&t[i], NULL, limited, NULL));
    for (int i = 0; i < 6; i++) TRY(pthread_join(t[i], NULL));
    sem_destroy(&slots);
    printf("never more than 2 threads inside at once: %s (the maximum observed depends on scheduling, but is never above 2)\n", atomic_load(&max_inside) <= 2 ? "yes" : "NO");
}

/* ===== 5. producer-consumer with condition variables ====================== */
#define BUF 4
#define ITEMS_PER_PRODUCER 1000
static int ring[BUF], head, tail, count;
static pthread_mutex_t qm = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t not_full = PTHREAD_COND_INITIALIZER, not_empty = PTHREAD_COND_INITIALIZER;
static long consumed_sum; static int consumed_count;
static void *producer(void *arg)
{
    int base = (int)(size_t)arg;
    for (int i = 1; i <= ITEMS_PER_PRODUCER; i++) {
        pthread_mutex_lock(&qm);
        while (count == BUF) pthread_cond_wait(&not_full, &qm);            /* wait in a loop: re-check the predicate */
        ring[tail] = base + i; tail = (tail + 1) % BUF; count++;
        pthread_cond_signal(&not_empty); pthread_mutex_unlock(&qm);
    }
    return NULL;
}
static void *consumer(void *arg)
{
    (void)arg;
    for (;;) {
        pthread_mutex_lock(&qm);
        while (count == 0 && consumed_count < 2 * ITEMS_PER_PRODUCER) pthread_cond_wait(&not_empty, &qm);
        if (count == 0) { pthread_mutex_unlock(&qm); pthread_cond_broadcast(&not_empty); return NULL; }   /* all done: wake siblings */
        int v = ring[head]; head = (head + 1) % BUF; count--; consumed_sum += v; consumed_count++;
        pthread_cond_signal(&not_full);
        if (consumed_count == 2 * ITEMS_PER_PRODUCER) pthread_cond_broadcast(&not_empty);
        pthread_mutex_unlock(&qm);
    }
}
static void demo_producer_consumer(void)
{
    printf("\n=== producer-consumer (bounded buffer of %d, 2 producers, 2 consumers) ===\n", BUF);
    pthread_t p[2], c[2];
    TRY(pthread_create(&p[0], NULL, producer, (void *)(size_t)0));
    TRY(pthread_create(&p[1], NULL, producer, (void *)(size_t)10000));
    for (int i = 0; i < 2; i++) TRY(pthread_create(&c[i], NULL, consumer, NULL));
    for (int i = 0; i < 2; i++) { TRY(pthread_join(p[i], NULL)); TRY(pthread_join(c[i], NULL)); }
    long expected = 0; for (int i = 1; i <= ITEMS_PER_PRODUCER; i++) expected += i + (10000 + i);
    printf("consumed %d items, sum %ld, expected sum %ld -> %s\n", consumed_count, consumed_sum, expected, consumed_sum == expected ? "no item lost or duplicated" : "MISMATCH");
}

/* ===== 6. dining philosophers (resource ordering prevents deadlock) ======= */
#define PHIL 5
static pthread_mutex_t fork_m[PHIL]; static atomic_int meals[PHIL];
static void *philosopher(void *arg)
{
    int id = (int)(size_t)arg, left = id, right = (id + 1) % PHIL;
    int first = left < right ? left : right, second = left < right ? right : left;     /* always take the LOWER-numbered fork first */
    for (int i = 0; i < 200; i++) {
        pthread_mutex_lock(&fork_m[first]); pthread_mutex_lock(&fork_m[second]);
        atomic_fetch_add(&meals[id], 1);                                              /* eat */
        pthread_mutex_unlock(&fork_m[second]); pthread_mutex_unlock(&fork_m[first]);
    }
    return NULL;
}
static void demo_philosophers(void)
{
    printf("\n=== dining philosophers ===\n");
    pthread_t t[PHIL];
    for (int i = 0; i < PHIL; i++) TRY(pthread_mutex_init(&fork_m[i], NULL));
    for (int i = 0; i < PHIL; i++) TRY(pthread_create(&t[i], NULL, philosopher, (void *)(size_t)i));
    for (int i = 0; i < PHIL; i++) TRY(pthread_join(t[i], NULL));
    int total = 0; for (int i = 0; i < PHIL; i++) total += atomic_load(&meals[i]);
    printf("total meals = %d (expected %d), no deadlock. A circular wait (everyone grabs left first) could deadlock; a global lock order breaks the cycle.\n", total, PHIL * 200);
}

/* ===== 7. memory ordering: release/acquire message passing ================ */
static int payload; static atomic_int ready;
static void *msg_producer(void *arg) { (void)arg; payload = 12345; atomic_store_explicit(&ready, 1, memory_order_release); return NULL; }
static void *msg_consumer(void *arg)
{
    int *out = arg;
    while (!atomic_load_explicit(&ready, memory_order_acquire)) { }          /* acquire pairs with release */
    *out = payload;                                                          /* guaranteed to see 12345 */
    return NULL;
}
static void demo_memory_order(void)
{
    printf("\n=== memory ordering and C11 atomics ===\n");
    int seen = 0; pthread_t a, b;
    TRY(pthread_create(&b, NULL, msg_consumer, &seen)); TRY(pthread_create(&a, NULL, msg_producer, NULL));
    TRY(pthread_join(a, NULL)); TRY(pthread_join(b, NULL));
    printf("release/acquire: consumer saw payload %d after observing ready=1 (relaxed ordering would NOT guarantee this)\n", seen);
    atomic_int v = 10; int expected = 10;
    while (!atomic_compare_exchange_weak(&v, &expected, expected * 3)) { }   /* CAS loop: the building block of lock-free code */
    printf("compare-and-swap loop turned 10 into %d; orderings: relaxed (atomicity only) < acquire/release (pairwise) < seq_cst (default, one global order)\n", atomic_load(&v));
    atomic_flag spin = ATOMIC_FLAG_INIT;
    int got1 = !atomic_flag_test_and_set(&spin), got2 = !atomic_flag_test_and_set(&spin); atomic_flag_clear(&spin);
    printf("atomic_flag spinlock: first acquire %s, second acquire %s while held\n", got1 ? "succeeds" : "fails", got2 ? "succeeds" : "fails");
}

int main(void)
{
    demo_lifecycle();
    demo_mutex();
    demo_rwlock();
    demo_semaphore();
    demo_producer_consumer();
    demo_philosophers();
    demo_memory_order();
    return 0;
}
