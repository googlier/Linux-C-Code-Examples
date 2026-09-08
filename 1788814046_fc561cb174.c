#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
static int* instance = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getInstance() {
    pthread_mutex_lock(&mutex);
    if (instance == NULL) {
        instance = (int*)malloc(sizeof(int));
        *instance = rand() % 100;
    }
    pthread_mutex_unlock(&mutex);
    return instance;
}

int main() {
    srand(time(NULL));
    int* value = getInstance();
    printf("Random Value: %d\n", *value);
    free(instance);
    return 0;
}