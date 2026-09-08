#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* get_object(int value) {
    if (pool_index >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = value;
    object_pool[pool_index++] = obj;
    return obj;
}

void release_object(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = object_pool[--pool_index];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        int value = rand() % 100;
        Object* obj = get_object(value);
        if (obj != NULL) {
            printf("Created object with value: %d\n", obj->value);
        } else {
            printf("Object pool is full\n");
        }
    }

    for (int i = 0; i < pool_index; i++) {
        release_object(object_pool[i]);
    }

    return 0;
}