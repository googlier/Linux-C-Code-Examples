#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static int *singleton_instance = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (singleton_instance == NULL) {
            singleton_instance = (int*)malloc(sizeof(int));
            *singleton_instance = rand() % 100;
        }
        pthread_mutex_unlock(&mutex);
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));

    int *instance1 = get_singleton_instance();
    int *instance2 = get_singleton_instance();

    printf("Instance1: %d\n", *instance1);
    printf("Instance2: %d\n", *instance2);

    if (*instance1 == *instance2) {
        printf("Singleton pattern works!\n");
    } else {
        printf("Singleton pattern failed!\n");
    }

    free(instance1);
    return 0;
}