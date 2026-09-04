#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
static int* singletonArray = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getSingletonArray() {
    if (singletonArray == NULL) {
        pthread_mutex_lock(&mutex);
        if (singletonArray == NULL) {
            singletonArray = (int*)malloc(ARRAY_SIZE * sizeof(int));
            if (singletonArray != NULL) {
                srand(time(NULL));
                for (int i = 0; i < ARRAY_SIZE; i++) {
                    singletonArray[i] = rand() % 100;
                }
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return singletonArray;
}

void printArray(int* array, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    int* array = getSingletonArray();
    printf("Array elements: ");
    printArray(array, ARRAY_SIZE);
    return 0;
}