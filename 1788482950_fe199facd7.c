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
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.count++;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
    return 0;
}