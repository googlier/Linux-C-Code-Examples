#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
static int* sharedArray = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getSharedArray() {
    pthread_mutex_lock(&mutex);
    if (sharedArray == NULL) {
        sharedArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (sharedArray == NULL) {
            pthread_mutex_unlock(&mutex);
            return NULL;
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            sharedArray[i] = rand() % 100;
        }
    }
    pthread_mutex_unlock(&mutex);
    return sharedArray;
}

void freeSharedArray() {
    pthread_mutex_lock(&mutex);
    if (sharedArray != NULL) {
        free(sharedArray);
        sharedArray = NULL;
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    srand(time(NULL));
    int* array = getSharedArray();
    if (array == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return 1;
    }
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    freeSharedArray();
    return 0;
}