#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
static int instance_count = 0;
static int* instance = NULL;

int* getInstance() {
    if (instance_count < MAX_INSTANCES) {
        instance = (int*)malloc(sizeof(int));
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        *instance = rand() % 100;
        instance_count++;
    }
    return instance;
}

int main() {
    srand(time(0));
    int* singletonInstance = getInstance();
    printf("Singleton Instance Value: %d\n", *singletonInstance);

    // Double-Checked Locking Pattern for thread-safe instance creation
    if (instance_count == 0) {
        pthread_mutex_t mutex;
        pthread_mutex_init(&mutex, NULL);
        pthread_mutex_lock(&mutex);
        if (instance_count == 0) {
            instance = (int*)malloc(sizeof(int));
            if (instance == NULL) {
                printf("Memory allocation failed\n");
                exit(1);
            }
            *instance = rand() % 100;
            instance_count++;
        }
        pthread_mutex_unlock(&mutex);
    }

    int* singletonInstance2 = getInstance();
    printf("Singleton Instance Value (Thread Safe): %d\n", *singletonInstance2);

    free(instance);
    pthread_mutex_destroy(&mutex);

    return 0;
}