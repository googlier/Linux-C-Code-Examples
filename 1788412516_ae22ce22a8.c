#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
    int used;
} Object;

Object object_pool[MAX_OBJECTS];

Object* get_object() {
    static Object* last_used = NULL;
    if (last_used == NULL) {
        last_used = &object_pool[0];
    }
    while (last_used->used) {
        last_used++;
        if (last_used == &object_pool[MAX_OBJECTS]) {
            last_used = &object_pool[0];
        }
    }
    last_used->used = 1;
    return last_used;
}

void release_object(Object* obj) {
    obj->used = 0;
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_OBJECTS; i++) {
        object_pool[i].data = rand() % 100;
        object_pool[i].used = 0;
    }

    Object* obj1 = get_object();
    printf("Object 1 data: %d\n", obj1->data);
    release_object(obj1);

    Object* obj2 = get_object();
    printf("Object 2 data: %d\n", obj2->data);
    release_object(obj2);

    return 0;
}