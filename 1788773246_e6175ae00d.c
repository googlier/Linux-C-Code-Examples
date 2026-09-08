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

Object* get_object() {
    if (pool_index >= MAX_OBJECTS) {
        printf("Pool overflow!\n");
        return NULL;
    }
    if (object_pool[pool_index] == NULL) {
        object_pool[pool_index] = (Object*)malloc(sizeof(Object));
    }
    object_pool[pool_index]->data = rand() % 100;
    return object_pool[pool_index++];
}

void release_object(Object* obj) {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (object_pool[i] == obj) {
            object_pool[i] = NULL;
            pool_index = i + 1;
            return;
        }
    }
    printf("Object not found in pool!\n");
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Object* obj = get_object();
        printf("Object %d: %d\n", i, obj->data);
    }

    for (int i = 0; i < 5; i++) {
        Object* obj = object_pool[i];
        release_object(obj);
    }

    return 0;
}