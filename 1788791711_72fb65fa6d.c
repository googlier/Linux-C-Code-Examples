#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int data[ARRAY_SIZE];
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.count == 0) {
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count = 1;
    }
    return &instance;
}

int main() {
    Singleton* instance = getInstance();
    printf("Random numbers:\n");
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
    return 0;
}