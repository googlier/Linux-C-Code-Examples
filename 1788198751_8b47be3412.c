#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singletonInstance = NULL;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* SingletonGetInstance() {
    if (singletonInstance == NULL) {
        pthread_mutex_lock(&mutex);
        if (singletonInstance == NULL) {
            singletonInstance = malloc(sizeof(int));
            *(int*)singletonInstance = rand() % 100;
        }
        pthread_mutex_unlock(&mutex);
    }
    return singletonInstance;
}

int main() {
    srand(time(NULL));
    void* instance1 = SingletonGetInstance();
    void* instance2 = SingletonGetInstance();

    if (*(int*)instance1 == *(int*)instance2) {
        printf("Singleton pattern works correctly. Both instances have the same value: %d\n", *(int*)instance1);
    } else {
        printf("Singleton pattern does not work correctly. Instances have different values.\n");
    }

    free(instance1);
    return 0;
}