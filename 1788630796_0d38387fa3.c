#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 5

typedef struct {
    int id;
    int value;
} Object;

typedef struct {
    Object* objects[MAX_OBJECTS];
    int count;
} ObjectPool;

ObjectPool* getObjectPool() {
    static ObjectPool pool;
    static int initialized = 0;

    if (!initialized) {
        for (int i = 0; i < MAX_OBJECTS; i++) {
            pool.objects[i] = (Object*)malloc(sizeof(Object));
            pool.objects[i]->id = i;
            pool.objects[i]->value = rand() % 100;
        }
        pool.count = MAX_OBJECTS;
        initialized = 1;
    }

    return &pool;
}

Object* getObject() {
    ObjectPool* pool = getObjectPool();
    if (pool->count > 0) {
        return pool->objects[--pool->count];
    }
    return NULL;
}

void freeObject(Object* obj) {
    ObjectPool* pool = getObjectPool();
    if (pool->count < MAX_OBJECTS) {
        pool->objects[pool->count++] = obj;
    }
}

int main() {
    srand(time(NULL));

    Object* obj1 = getObject();
    if (obj1) {
        printf("Object 1 ID: %d, Value: %d\n", obj1->id, obj1->value);
        freeObject(obj1);
    }

    Object* obj2 = getObject();
    if (obj2) {
        printf("Object 2 ID: %d, Value: %d\n", obj2->id, obj2->value);
        freeObject(obj2);
    }

    return 0;
}