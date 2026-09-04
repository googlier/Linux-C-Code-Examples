#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
typedef struct {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0};
    if (instance.data == NULL) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void displayData(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    Singleton* singleton = getInstance();
    displayData(singleton);
    return 0;
}