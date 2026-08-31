#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int *data;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = { .data = NULL, .count = 0 };
    if (instance.data == NULL) {
        instance.data = (int*)malloc(SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

int main() {
    Singleton *singleton = getInstance();
    printf("Random numbers:\n");
    for (int i = 0; i < singleton->count; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    free(singleton->data);
    return 0;
}