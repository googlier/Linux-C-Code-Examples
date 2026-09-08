#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design pattern: Singleton
// Singleton instance
int* singletonInstance = NULL;

// Function to get singleton instance
int* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        for (int i = 0; i < ARRAY_SIZE; i++) {
            singletonInstance[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

// Function to print array
void printArray(int* arr, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));

    int* instance = getInstance();
    printf("Singleton Array: ");
    printArray(instance, ARRAY_SIZE);

    // Clean up
    free(instance);

    return 0;
}