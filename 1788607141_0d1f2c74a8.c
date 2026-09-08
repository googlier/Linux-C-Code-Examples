#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
static int *instance = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getInstance() {
    if (instance == NULL) {
        pthread_mutex_lock(&mutex);
        if (instance == NULL) {
            instance = (int*)malloc(sizeof(int));
            *instance = rand() % MAX_NUM + 1;
        }
        pthread_mutex_unlock(&mutex);
    }
    return instance;
}

int main() {
    srand(time(NULL));

    int *num = getInstance();
    printf("Random number: %d\n", *num);

    free(num);
    pthread_mutex_destroy(&mutex);

    return 0;
}