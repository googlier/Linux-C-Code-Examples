#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void*));
    }
    return instance;
}

void SingletonDestroyInstance(void* instance) {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int* randomArray = malloc(SIZE * sizeof(int));

    for (int i = 0; i < SIZE; i++) {
        randomArray[i] = rand() % 100;
    }

    printf("Original Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", randomArray[i]);
    }
    printf("\n");

    qsort(randomArray, SIZE, sizeof(int), (int (*)(const void *, const void *))strcmp);

    printf("Sorted Array: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", randomArray[i]);
    }
    printf("\n");

    free(randomArray);

    SingletonDestroyInstance(SingletonGetInstance());

    return 0;
}