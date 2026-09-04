#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* create_object() {
    if (pool_index >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = rand() % 100;
    object_pool[pool_index++] = obj;
    return obj;
}

Object* get_object() {
    if (pool_index == 0) {
        printf("Object pool is empty\n");
        return NULL;
    }
    Object* obj = object_pool[--pool_index];
    return obj;
}

void destroy_object(Object* obj) {
    free(obj);
}

int main() {
    srand(time(NULL));

    Object* obj1 = create_object();
    printf("Object1 data: %d\n", obj1->data);

    Object* obj2 = get_object();
    if (obj2 != obj1) {
        printf("Object2 data: %d\n", obj2->data);
        destroy_object(obj2);
    }

    return 0;
}