#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 5

typedef struct {
    int value;
} Object;

Object* instance[MAX_OBJECTS];

Object* getInstance(int index) {
    if (instance[index] == NULL) {
        instance[index] = (Object*)malloc(sizeof(Object));
        instance[index]->value = rand() % 100;
    }
    return instance[index];
}

void destroyInstance(int index) {
    if (instance[index] != NULL) {
        free(instance[index]);
        instance[index] = NULL;
    }
}

// Problem: Generate 5 random numbers and print them using a Singleton pattern to ensure only one instance is created for each number.

int main() {
    srand(time(0));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        Object* obj = getInstance(i);
        printf("Object %d: %d\n", i, obj->value);
    }
    for (int i = 0; i < MAX_OBJECTS; i++) {
        destroyInstance(i);
    }
    return 0;
}