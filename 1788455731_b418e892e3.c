#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject(int data) {
    if (pool_index < MAX_OBJECTS) {
        object_pool[pool_index] = (Object*)malloc(sizeof(Object));
        object_pool[pool_index]->data = data;
        object_pool[pool_index]->id = pool_index;
        return object_pool[pool_index++];
    }
    return NULL;
}

void freeObject(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            free(object_pool[i]);
            object_pool[i] = NULL;
            break;
        }
    }
}

// Problem: Implement a simple random number generator that can generate numbers within a given range
// and use the Singleton design pattern to ensure only one instance exists

int main() {
    srand(time(NULL));

    int min = 10, max = 100;
    int random_count = 5;

    Object* obj = getObject(0);
    if (obj == NULL) {
        printf("Object pool is full\n");
        return 1;
    }

    for (int i = 0; i < random_count; i++) {
        obj->data = min + rand() % (max - min + 1);
        printf("Random Number %d: %d\n", i + 1, obj->data);
    }

    freeObject(obj);

    return 0;
}