#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_OBJECTS 10

typedef struct {
    int data;
} Object;

typedef struct {
    Object *objects[MAX_OBJECTS];
    int count;
} ObjectPool;

Object* getObject(ObjectPool *pool) {
    if (pool->count == MAX_OBJECTS) {
        return NULL;
    }
    Object *obj = (Object *)malloc(sizeof(Object));
    if (obj == NULL) {
        return NULL;
    }
    obj->data = rand() % 100;
    pool->objects[pool->count++] = obj;
    return obj;
}

void releaseObject(ObjectPool *pool, Object *obj) {
    for (int i = 0; i < pool->count; i++) {
        if (pool->objects[i] == obj) {
            free(obj);
            pool->objects[i] = pool->objects[--pool->count];
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    ObjectPool pool = {0};

    Object *obj1 = getObject(&pool);
    Object *obj2 = getObject(&pool);
    Object *obj3 = getObject(&pool);

    printf("Object 1 data: %d\n", obj1->data);
    printf("Object 2 data: %d\n", obj2->data);
    printf("Object 3 data: %d\n", obj3->data);

    releaseObject(&pool, obj2);

    printf("Object 2 released\n");

    Object *obj4 = getObject(&pool);

    printf("Object 4 data: %d\n", obj4->data);

    return 0;
}