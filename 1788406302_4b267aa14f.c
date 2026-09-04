#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern implementation
typedef struct {
    int *array;
    int size;
    int index;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.array = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        instance.size = ARRAY_SIZE;
        instance.index = 0;
        srand(time(0));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        initialized = 1;
    }
    return &instance;
}

// Function to get the next random element from the array
int getNextRandomElement() {
    Singleton *singleton = getInstance();
    if (singleton->index >= singleton->size) {
        singleton->index = 0;
    }
    return singleton->array[singleton->index++];
}

int main() {
    int randomElement = getNextRandomElement();
    printf("Random Element: %d\n", randomElement);
    return 0;
}