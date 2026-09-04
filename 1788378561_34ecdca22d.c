#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 1000000

// Singleton Design Pattern
typedef struct {
    int *data;
    size_t size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.data) {
        instance.data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (size_t i = 0; i < instance.size; ++i) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

void printRandomElement() {
    Singleton* instance = getInstance();
    int randomIndex = rand() % instance->size;
    printf("Random Element: %d\n", instance->data[randomIndex]);
}

int main() {
    printRandomElement();
    return 0;
}