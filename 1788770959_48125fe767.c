#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_count = 0;

Object* get_object() {
    if (pool_count > 0) {
        Object* obj = object_pool[--pool_count];
        obj->data = rand() % 100;
        return obj;
    } else {
        if (pool_count < MAX_OBJECTS) {
            Object* obj = (Object*)malloc(sizeof(Object));
            obj->id = pool_count;
            obj->data = rand() % 100;
            object_pool[pool_count++] = obj;
            return obj;
        }
        return NULL;
    }
}

void release_object(Object* obj) {
    object_pool[pool_count++] = obj;
}

int main() {
    srand(time(NULL));

    Object* obj1 = get_object();
    printf("Object 1 ID: %d, Data: %d\n", obj1->id, obj1->data);

    Object* obj2 = get_object();
    printf("Object 2 ID: %d, Data: %d\n", obj2->id, obj2->data);

    release_object(obj1);

    Object* obj3 = get_object();
    printf("Object 3 ID: %d, Data: %d\n", obj3->id, obj3->data);

    return 0;
}