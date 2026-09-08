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
    static Singleton instance;
    if (instance.count == 0) {
        instance.data = (int *)malloc(SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

int main() {
    Singleton *singleton = getInstance();
    printf("Random Numbers: ");
    for (int i = 0; i < SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    return 0;
}