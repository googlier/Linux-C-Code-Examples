#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstCall = 1;

    if (firstCall) {
        instance.data = (int *)malloc(10 * sizeof(int));
        instance.size = 0;
        instance.capacity = 10;
        firstCall = 0;
    }

    return &instance;
}

void addElement(Singleton *s, int value) {
    if (s->size == s->capacity) {
        s->capacity *= 2;
        s->data = (int *)realloc(s->data, s->capacity * sizeof(int));
    }
    s->data[s->size++] = value;
}

int getElement(Singleton *s, size_t index) {
    if (index >= s->size) {
        return -1; // Error index out of bounds
    }
    return s->data[index];
}

void freeInstance(Singleton *s) {
    free(s->data);
}

int main() {
    srand(time(0));
    Singleton *s = getInstance();

    for (int i = 0; i < 15; i++) {
        addElement(s, rand() % 100);
    }

    for (size_t i = 0; i < s->size; i++) {
        printf("%d ", getElement(s, i));
    }
    printf("\n");

    freeInstance(s);
    return 0;
}