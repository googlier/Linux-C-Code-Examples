#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
static int* singleton_array = NULL;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

int* getSingletonArray() {
    if (singleton_array == NULL) {
        pthread_mutex_lock(&mutex);
        if (singleton_array == NULL) {
            singleton_array = (int*)malloc(ARRAY_SIZE * sizeof(int));
            if (singleton_array == NULL) {
                exit(1);
            }
            srand(time(NULL));
            for (int i = 0; i < ARRAY_SIZE; i++) {
                singleton_array[i] = rand() % 100;
            }
        }
        pthread_mutex_unlock(&mutex);
    }
    return singleton_array;
}

void freeSingletonArray() {
    if (singleton_array != NULL) {
        free(singleton_array);
        singleton_array = NULL;
    }
}

int main() {
    int* array = getSingletonArray();
    printf("Array elements: ");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
    freeSingletonArray();
    return 0;
}