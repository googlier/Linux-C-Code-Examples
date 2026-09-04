#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject() {
    if (pool_index < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->data = rand() % 100;
        object_pool[pool_index++] = obj;
        return obj;
    } else {
        return NULL;
    }
}

void freeObject(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            object_pool[i] = NULL;
            free(obj);
            return;
        }
    }
}

int main() {
    srand(time(NULL));
    Object* obj = getObject();
    if (obj) {
        printf("Object data: %d\n", obj->data);
        freeObject(obj);
    } else {
        printf("Object pool is full\n");
    }
    return 0;
}