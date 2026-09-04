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
int object_count = 0;

Object* get_object(int id) {
    if (object_count == MAX_OBJECTS) {
        printf("Object pool is full!\n");
        return NULL;
    }

    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    obj->data = rand() % 100;

    object_pool[object_count++] = obj;
    return obj;
}

void release_object(Object* obj) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = NULL;
            object_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        Object* obj = get_object(i);
        if (obj) {
            printf("Object %d: ID=%d, Data=%d\n", i, obj->id, obj->data);
        } else {
            printf("Failed to get object %d\n", i);
        }
    }

    for (int i = 0; i < object_count; i++) {
        release_object(object_pool[i]);
    }

    return 0;
}