#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* sharedData = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getInstance() {
    if (sharedData == NULL) {
        pthread_mutex_lock(&mutex);
        if (sharedData == NULL) {
            sharedData = (int*)malloc(ARRAY_SIZE * sizeof(int));
            if (sharedData == NULL) {
                printf("Memory allocation failed\n");
                exit(1);
            }
            srand(time(NULL));
            for (int i = 0; i < ARRAY_SIZE; i++) {
                sharedData[i] = rand() % 100;
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return sharedData;
}

void freeInstance() {
    if (sharedData != NULL) {
        pthread_mutex_lock(&mutex);
        free(sharedData);
        sharedData = NULL;
        pthread_mutex_unlock(&mutex);
    }
}

void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int* data = getInstance();
    printArray(data, ARRAY_SIZE);
    freeInstance();
    return 0;
}