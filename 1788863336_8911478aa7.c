#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* Singleton_GetInstance() {
    pthread_mutex_lock(&mutex);
    if (singleton_instance == NULL) {
        singleton_instance = malloc(sizeof(int));
        if (singleton_instance == NULL) {
            pthread_mutex_unlock(&mutex);
            return NULL;
        }
        *(int*)singleton_instance = rand() % 100;
    }
    pthread_mutex_unlock(&mutex);
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    void* instance1 = Singleton_GetInstance();
    void* instance2 = Singleton_GetInstance();

    if (instance1 == instance2) {
        printf("Singleton instance is working correctly.\n");
    } else {
        printf("Singleton instance is not working correctly.\n");
    }

    free(instance1);
    pthread_mutex_destroy(&mutex);

    return 0;
}