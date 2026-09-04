#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

void* SingletonGetInstance(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void* SingletonGetInstanceThreadSafe(void) {
    static void* instance = NULL;
    if (instance == NULL) {
        pthread_mutex_t mutex;
        pthread_mutex_init(&mutex, NULL);
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = malloc(sizeof(void*));
        }
        pthread_mutex_unlock(&mutex);
        pthread_mutex_destroy(&mutex);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int* array = (int*)malloc(ARRAY_SIZE * sizeof(int));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % 100;
    }

    void* singleton = SingletonGetInstance();
    void* singletonThreadSafe = SingletonGetInstanceThreadSafe();

    free(array);
    free(singleton);
    free(singletonThreadSafe);

    return 0;
}