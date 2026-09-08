#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* create_object() {
    if (pool_index < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->id = pool_index;
        object_pool[pool_index++] = obj;
        return obj;
    }
    return NULL;
}

Object* get_object() {
    if (pool_index > 0) {
        return object_pool[--pool_index];
    }
    return create_object();
}

void destroy_object(Object* obj) {
    free(obj);
    pool_index++;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Object* obj = get_object();
        printf("Object ID: %d\n", obj->id);
        destroy_object(obj);
    }

    return 0;
}