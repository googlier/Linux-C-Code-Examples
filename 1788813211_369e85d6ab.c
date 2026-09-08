#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10
typedef struct {
    int id;
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < pool_count; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    if (pool_count < MAX_OBJECTS) {
        object_pool[pool_count] = (Object*)malloc(sizeof(Object));
        object_pool[pool_count]->id = id;
        object_pool[pool_count]->value = rand() % 100;
        pool_count++;
        return object_pool[pool_count - 1];
    }
    return NULL;
}

void free_objects() {
    for (int i = 0; i < pool_count; i++) {
        free(object_pool[i]);
    }
    pool_count = 0;
}

int main() {
    srand(time(NULL));

    int ids[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(ids) / sizeof(ids[0]);

    for (int i = 0; i < n; i++) {
        Object* obj = get_object(ids[i]);
        printf("Object ID: %d, Value: %d\n", obj->id, obj->value);
    }

    free_objects();

    return 0;
}