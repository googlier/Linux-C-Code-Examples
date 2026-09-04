#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern to manage a global counter
static int *counter = NULL;
static pthread_mutex_t counter_mutex = PTHREAD_MUTEX_INITIALIZER;

int get_global_counter() {
    pthread_mutex_lock(&counter_mutex);
    if (counter == NULL) {
        counter = (int *)malloc(sizeof(int));
        *counter = 0;
    }
    int value = *counter;
    pthread_mutex_unlock(&counter_mutex);
    return value;
}

void increment_global_counter() {
    pthread_mutex_lock(&counter_mutex);
    if (counter == NULL) {
        counter = (int *)malloc(sizeof(int));
        *counter = 0;
    }
    (*counter)++;
    pthread_mutex_unlock(&counter_mutex);
}

// Function to generate a random number between min and max (inclusive)
int random_between(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL));

    int threads_count = 5;
    pthread_t threads[threads_count];

    for (int i = 0; i < threads_count; i++) {
        pthread_create(&threads[i], NULL, (void *(*)(void *))increment_global_counter, NULL);
    }

    for (int i = 0; i < threads_count; i++) {
        pthread_join(threads[i], NULL);
    }

    int final_counter = get_global_counter();
    printf("Final counter value: %d\n", final_counter);

    return 0;
}