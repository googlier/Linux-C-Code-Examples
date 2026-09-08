#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_index = 0;

Object* get_object() {
    if (object_index >= MAX_OBJECTS) {
        printf("No more objects available\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = object_index++;
    object_pool[obj->id] = obj;
    return obj;
}

void free_object(Object* obj) {
    if (obj == NULL) return;
    free(obj);
    for (int i = obj->id; i < object_index - 1; i++) {
        object_pool[i] = object_pool[i + 1];
    }
    object_index--;
}

int main() {
    srand(time(NULL));
    Object* obj1 = get_object();
    Object* obj2 = get_object();
    Object* obj3 = get_object();

    printf("Object 1 ID: %d\n", obj1->id);
    printf("Object 2 ID: %d\n", obj2->id);
    printf("Object 3 ID: %d\n", obj3->id);

    free_object(obj1);
    free_object(obj2);

    Object* obj4 = get_object();
    Object* obj5 = get_object();

    printf("Object 4 ID: %d\n", obj4->id);
    printf("Object 5 ID: %d\n", obj5->id);

    return 0;
}