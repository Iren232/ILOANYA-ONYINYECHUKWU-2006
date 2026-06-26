#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define INCREMENTS_PER_THREAD 100000

/* Change to 0 to observe race condition */
#define USE_MUTEX 1

long long shared_counter = 0;
pthread_mutex_t lock;

void* increment_counter(void* arg) {
    for (int i = 0; i < INCREMENTS_PER_THREAD; i++) {

        if (USE_MUTEX)
            pthread_mutex_lock(&lock);

        shared_counter++;

        if (USE_MUTEX)
            pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];

    if (USE_MUTEX)
        pthread_mutex_init(&lock, NULL);

    printf("Starting %d threads...\n", NUM_THREADS);
    printf("Mutex Protection: %s\n",
           USE_MUTEX ? "ENABLED" : "DISABLED");

    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_create(&threads[i], NULL,
                           increment_counter, NULL) != 0) {
            perror("pthread_create");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    long long expected =
        (long long)NUM_THREADS * INCREMENTS_PER_THREAD;

    printf("\nExpected Counter Value: %lld\n", expected);
    printf("Actual Counter Value:   %lld\n", shared_counter);

    if (shared_counter == expected)
        printf("SUCCESS: Data synchronized.\n");
    else
        printf("FAILURE: Race condition occurred.\n");

    if (USE_MUTEX)
        pthread_mutex_destroy(&lock);

    return 0;
}