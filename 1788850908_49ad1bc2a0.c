#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* get_object(int id) {
    if (pool_index < MAX_OBJECTS) {
        object_pool[pool_index] = (Object*)malloc(sizeof(Object));
        object_pool[pool_index]->id = id;
        object_pool[pool_index]->value = rand() % 100;
        pool_index++;
    }
    return object_pool[id % MAX_OBJECTS];
}

void release_object(Object* obj) {
    int i;
    for (i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            free(object_pool[i]);
            object_pool[i] = NULL;
            return;
        }
    }
}

int main() {
    srand(time(0));
    Object* obj1 = get_object(1);
    printf("Object 1 ID: %d, Value: %d\n", obj1->id, obj1->value);
    release_object(obj1);
    return 0;
}