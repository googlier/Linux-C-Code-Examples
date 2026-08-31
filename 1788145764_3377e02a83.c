#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    int value;
} Object;

Object *object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* getObject(int id) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i]->id == id) {
            return object_pool[i];
        }
    }
    if (pool_index < MAX_OBJECTS) {
        object_pool[pool_index] = (Object*)malloc(sizeof(Object));
        object_pool[pool_index]->id = id;
        object_pool[pool_index]->value = rand() % 100;
        pool_index++;
        return object_pool[pool_index - 1];
    }
    return NULL;
}

void releaseObject(Object* obj) {
    for (int i = 0; i < pool_index; i++) {
        if (object_pool[i] == obj) {
            free(object_pool[i]);
            object_pool[i] = NULL;
            for (int j = i; j < pool_index - 1; j++) {
                object_pool[j] = object_pool[j + 1];
            }
            pool_index--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Object* obj1 = getObject(1);
    Object* obj2 = getObject(2);
    printf("Object 1 ID: %d, Value: %d\n", obj1->id, obj1->value);
    printf("Object 2 ID: %d, Value: %d\n", obj2->id, obj2->value);
    releaseObject(obj1);
    releaseObject(obj2);
    return 0;
}