#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_OBJECTS 5
typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject() {
    if (pool_index < MAX_OBJECTS) {
        object_pool[pool_index] = malloc(sizeof(Object));
        object_pool[pool_index]->id = pool_index + 1;
        return object_pool[pool_index++];
    }
    return NULL;
}

void freeObject(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            free(obj);
            object_pool[i] = NULL;
            if (i < pool_index - 1) {
                object_pool[i] = object_pool[pool_index - 1];
            }
            pool_index--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = getObject();
    Object* obj2 = getObject();
    Object* obj3 = getObject();
    Object* obj4 = getObject();
    Object* obj5 = getObject();
    Object* obj6 = getObject();

    if (obj6 != NULL) {
        printf("Too many objects\n");
    } else {
        printf("Object created successfully\n");
        freeObject(obj1);
        freeObject(obj2);
        freeObject(obj3);
        freeObject(obj4);
        freeObject(obj5);
    }

    return 0;
}