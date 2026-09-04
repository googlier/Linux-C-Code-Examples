#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100

typedef struct {
    int id;
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        object_pool[object_count] = (Object*)malloc(sizeof(Object));
        object_pool[object_count]->id = id;
        object_pool[object_count]->value = rand() % 100;
        object_count++;
        return object_pool[object_count - 1];
    }
    return NULL;
}

void free_all_objects() {
    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }
    object_count = 0;
}

int main() {
    srand(time(NULL));

    Object* obj1 = get_object(1);
    Object* obj2 = get_object(2);
    Object* obj3 = get_object(1);

    if (obj1 == obj3) {
        printf("Object 1 and Object 3 are the same\n");
    } else {
        printf("Object 1 and Object 3 are different\n");
    }

    free_all_objects();

    return 0;
}