#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* singleton_instance = NULL;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* singleton_get_instance(void) {
    if (singleton_instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (singleton_instance == NULL) {
            singleton_instance = malloc(sizeof(int));
            * (int*) singleton_instance = rand() % 100;
        }
        pthread_mutex_unlock(&mutex);
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 5; i++) {
        printf("Instance %d: %d\n", i, *(int*)singleton_get_instance());
    }
    return 0;
}