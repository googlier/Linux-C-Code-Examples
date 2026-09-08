#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* objects[MAX_OBJECTS];
int object_count = 0;

Object* create_object(int data) {
    if (object_count >= MAX_OBJECTS) {
        printf("Cannot create more objects\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    if (obj == NULL) {
        printf("Memory allocation failed\n");
        return NULL;
    }
    obj->data = data;
    objects[object_count++] = obj;
    return obj;
}

Object* get_object(int index) {
    if (index < 0 || index >= object_count) {
        printf("Invalid index\n");
        return NULL;
    }
    return objects[index];
}

void delete_object(int index) {
    if (index < 0 || index >= object_count) {
        printf("Invalid index\n");
        return;
    }
    Object* obj = objects[index];
    free(obj);
    for (int i = index; i < object_count - 1; i++) {
        objects[i] = objects[i + 1];
    }
    object_count--;
}

int main() {
    srand(time(0));
    int data = rand() % 100;
    Object* obj = create_object(data);
    if (obj != NULL) {
        printf("Object created with data: %d\n", obj->data);
        int index = rand() % object_count;
        Object* obj2 = get_object(index);
        if (obj2 != NULL) {
            printf("Object retrieved with data: %d\n", obj2->data);
            delete_object(index);
            printf("Object deleted\n");
        }
    }
    return 0;
}