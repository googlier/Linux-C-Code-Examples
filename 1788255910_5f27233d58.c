#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* singleton_instance = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* get_singleton_instance() {
    pthread_mutex_lock(&mutex);
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % 100; // Initialize with a random value
    }
    pthread_mutex_unlock(&mutex);
    return singleton_instance;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    int* instance1 = get_singleton_instance();
    printf("Instance 1: %d\n", *instance1);

    int* instance2 = get_singleton_instance();
    printf("Instance 2: %d\n", *instance2);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    free(instance1);
    return 0;
}