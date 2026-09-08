#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* create_object() {
    if (pool_index < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->data = rand() % 100;
        object_pool[pool_index++] = obj;
        return obj;
    } else {
        printf("Object pool is full\n");
        return NULL;
    }
}

void destroy_object(Object* obj) {
    free(obj);
    int i;
    for (i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            object_pool[i] = object_pool[--pool_index];
            break;
        }
    }
}

Object* get_object() {
    if (pool_index > 0) {
        Object* obj = object_pool[--pool_index];
        return obj;
    } else {
        return create_object();
    }
}

void release_object(Object* obj) {
    destroy_object(obj);
}

int main() {
    srand(time(0));
    Object* obj1 = get_object();
    printf("Object 1 data: %d\n", obj1->data);
    release_object(obj1);
    Object* obj2 = get_object();
    printf("Object 2 data: %d\n", obj2->data);
    release_object(obj2);
    return 0;
}