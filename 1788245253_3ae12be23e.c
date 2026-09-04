#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* Singleton(void* (*constructor)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = constructor();
    }
    return instance;
}

void* createNumberGenerator() {
    srand(time(NULL));
    return Singleton(&createNumberGenerator);
}

int* generateNumbers(int count) {
    int* numbers = (int*)malloc(count * sizeof(int));
    for (int i = 0; i < count; i++) {
        numbers[i] = rand() % MAX;
    }
    return numbers;
}

int main() {
    int count = 5;
    int* numbers = generateNumbers(count);
    printf("Generated numbers: ");
    for (int i = 0; i < count; i++) {
        printf("%d ", numbers[i]);
    }
    printf("\n");
    free(numbers);
    return 0;
}