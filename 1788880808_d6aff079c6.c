#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

void* allocateMemory(size_t size) {
    void* ptr = malloc(size);
    if (ptr == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    return ptr;
}

void deallocateMemory(void* ptr) {
    free(ptr);
}

void copyArray(int* source, int* destination, size_t size) {
    for (size_t i = 0; i < size; i++) {
        destination[i] = source[i];
    }
}

int* createShuffledArray(int* original, size_t size) {
    int* shuffled = allocateMemory(size * sizeof(int));
    copyArray(original, shuffled, size);
    for (size_t i = 0; i < size; i++) {
        size_t j = generateRandomNumber(i, size - 1);
        int temp = shuffled[i];
        shuffled[i] = shuffled[j];
        shuffled[j] = temp;
    }
    return shuffled;
}

void printArray(int* array, size_t size) {
    for (size_t i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    int size = 10;
    int* original = allocateMemory(size * sizeof(int));
    for (size_t i = 0; i < size; i++) {
        original[i] = i + 1;
    }

    int* shuffled = createShuffledArray(original, size);
    printf("Original array: ");
    printArray(original, size);
    printf("Shuffled array: ");
    printArray(shuffled, size);

    deallocateMemory(original);
    deallocateMemory(shuffled);

    return 0;
}