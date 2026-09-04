#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = (int *)malloc(ARRAY_SIZE * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
        instance.size = ARRAY_SIZE;
        initialized = 1;
    }

    return &instance;
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    int target = rand() % 100;
    int found = 0;

    for (int i = 0; i < singleton->size; i++) {
        if (singleton->data[i] == target) {
            printf("Target %d found at index %d\n", target, i);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Target %d not found\n", target);
    }

    free(singleton->data);
    return 0;
}