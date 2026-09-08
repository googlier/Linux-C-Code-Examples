#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* getObject() {
    if (object_count < MAX_OBJECTS) {
        Object* obj = (Object*)malloc(sizeof(Object));
        obj->data = rand() % 100;
        object_pool[object_count++] = obj;
        return obj;
    } else {
        printf("Object pool is full\n");
        return NULL;
    }
}

void freeObject(Object* obj) {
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

    Object* obj1 = getObject();
    Object* obj2 = getObject();
    Object* obj3 = getObject();

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    printf("Object 3 data: %d\n", obj3->data);

    freeObject(obj2);
    freeObject(obj1);
    freeObject(obj3);

    return 0;
}