#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
    int used;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* get_object() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        if (!object_pool[i]->used) {
            object_pool[i]->used = 1;
            return object_pool[i];
        }
    }
    Object* new_obj = (Object*)malloc(sizeof(Object));
    new_obj->value = rand() % 100;
    new_obj->used = 1;
    object_pool[pool_index++] = new_obj;
    return new_obj;
}

void release_object(Object* obj) {
    obj->used = 0;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_OBJECTS + 5; i++) {
        Object* obj = get_object();
        printf("Object %d: Value %d\n", i, obj->value);
        release_object(obj);
    }

    for (int i = 0; i < pool_index; i++) {
        free(object_pool[i]);
    }

    return 0;
}