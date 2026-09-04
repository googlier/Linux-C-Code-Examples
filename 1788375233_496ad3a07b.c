#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

typedef struct {
    int value;
    int count;
    int* array;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(MAX * sizeof(int));
        instance.count = 0;
        initialized = 1;
    }
    return &instance;
}

// Utility function to shuffle array
void shuffle(int* array, size_t n) {
    srand(time(NULL));
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = rand() % (i + 1);
        int temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }
}

int main() {
    Singleton* singleton = getInstance();
    for (int i = 0; i < MAX; i++) {
        singleton->array[i] = i;
    }
    shuffle(singleton->array, MAX);
    for (int i = 0; i < MAX; i++) {
        printf("%d ", singleton->array[i]);
    }
    printf("\n");
    free(singleton->array);
    return 0;
}