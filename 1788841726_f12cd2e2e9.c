#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int value;
} Object;

Object* Object_pool[MAX_OBJECTS];
int Object_count = 0;

Object* get_object() {
    if (Object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = rand() % 100;
    Object_pool[Object_count++] = obj;
    return obj;
}

void release_object(Object* obj) {
    for (int i = 0; i < Object_count; i++) {
        if (Object_pool[i] == obj) {
            free(obj);
            Object_pool[i] = NULL;
            break;
        }
    }
}

int main() {
    srand(time(0));
    for (int i = 0; i < 10; i++) {
        Object* obj = get_object();
        if (obj != NULL) {
            printf("Object %d: Value = %d\n", i, obj->value);
            release_object(obj);
        } else {
            printf("Failed to get object\n");
        }
    }
    return 0;
}