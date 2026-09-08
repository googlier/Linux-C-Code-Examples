#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int data;
    int* array;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int init = 0;
    if (!init) {
        instance.array = (int*)malloc(SIZE * sizeof(int));
        instance.size = SIZE;
        for (int i = 0; i < SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        init = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->array[rand() % singleton->size]);
    return 0;
}