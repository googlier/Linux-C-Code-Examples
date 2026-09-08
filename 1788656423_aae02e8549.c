#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_count = 0;

Object* get_object() {
    if (pool_count == MAX_OBJECTS) {
        printf("Object pool is full!\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = rand() % 100;
    object_pool[pool_count++] = obj;
    return obj;
}

void release_object(Object* obj) {
    int i;
    for (i = 0; i < pool_count; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = object_pool[--pool_count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = get_object();
    printf("Object 1 data: %d\n", obj1->data);

    Object* obj2 = get_object();
    printf("Object 2 data: %d\n", obj2->data);

    release_object(obj1);
    printf("Object 1 has been released\n");

    Object* obj3 = get_object();
    printf("Object 3 data: %d\n", obj3->data);

    for (int i = 0; i < pool_count; i++) {
        free(object_pool[i]);
    }

    return 0;
}