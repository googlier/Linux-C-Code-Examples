#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object() {
    if (object_count < MAX_OBJECTS) {
        Object* new_object = (Object*)malloc(sizeof(Object));
        new_object->data = rand() % 100;
        object_pool[object_count++] = new_object;
        return new_object;
    } else {
        return NULL;
    }
}

void release_object(Object* obj) {
    int i;
    for (i = 0; i < object_count; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = NULL;
            while (i < object_count - 1) {
                object_pool[i] = object_pool[i + 1];
                i++;
            }
            object_count--;
            return;
        }
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = get_object();
    Object* obj2 = get_object();
    Object* obj3 = get_object();
    Object* obj4 = get_object();
    Object* obj5 = get_object();
    Object* obj6 = get_object(); // This should return NULL

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    printf("Object 3 data: %d\n", obj3->data);
    printf("Object 4 data: %d\n", obj4->data);
    printf("Object 5 data: %d\n", obj5->data);
    printf("Object 6 data: %d\n", obj6 == NULL ? -1 : obj6->data);

    release_object(obj1);
    release_object(obj3);
    release_object(obj5);

    obj6 = get_object();
    printf("Object 6 data after release: %d\n", obj6 == NULL ? -1 : obj6->data);

    return 0;
}