#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_count = 0;

Object* get_object() {
    if (pool_count < MAX_OBJECTS) {
        object_pool[pool_count] = (Object*)malloc(sizeof(Object));
        object_pool[pool_count]->value = rand() % 100;
        return object_pool[pool_count++];
    }
    return NULL;
}

void free_object(Object* obj) {
    for (int i = 0; i < pool_count; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = object_pool[--pool_count];
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = get_object();
    Object* obj2 = get_object();
    Object* obj3 = get_object();

    printf("Object 1 value: %d\n", obj1->value);
    printf("Object 2 value: %d\n", obj2->value);
    printf("Object 3 value: %d\n", obj3->value);

    free_object(obj2);
    Object* obj4 = get_object();
    printf("Object 4 value: %d\n", obj4->value);

    return 0;
}