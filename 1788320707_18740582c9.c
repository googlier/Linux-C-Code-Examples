#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
    char name[20];
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_count = 0;

Object* get_object() {
    if (pool_count == 0) {
        return NULL;
    }
    pool_count--;
    return object_pool[pool_count];
}

void release_object(Object* obj) {
    if (pool_count < MAX_OBJECTS) {
        object_pool[pool_count++] = obj;
    }
}

void init_pool() {
    for (int i = 0; i < MAX_OBJECTS; i++) {
        object_pool[i] = (Object*)malloc(sizeof(Object));
        object_pool[i]->id = i + 1;
        snprintf(object_pool[i]->name, sizeof(object_pool[i]->name), "Object%d", i + 1);
    }
}

// Factory Design Pattern
typedef struct {
    int type;
    Object* (*create)();
} Factory;

Object* create_object(int type) {
    switch (type) {
        case 1: return get_object();
        case 2: return get_object();
        default: return NULL;
    }
}

Factory factories[] = {
    {1, create_object},
    {2, create_object}
};

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int type) {
    Object* obj = factories[type - 1].create(type);
    if (obj != NULL) {
        printf("Using object %d: %s\n", obj->id, obj->name);
        release_object(obj);
    } else {
        printf("Object pool is empty\n");
    }
}

void strategy2(int type) {
    Object* obj = factories[type - 1].create(type);
    if (obj != NULL) {
        printf("Using object %d: %s\n", obj->id, obj->name);
        release_object(obj);
    } else {
        printf("Object pool is empty\n");
    }
}

Strategy strategies[] = {
    {strategy1},
    {strategy2}
};

int main() {
    srand(time(NULL));

    init_pool();

    int type = rand() % 2 + 1;
    strategies[type - 1].execute(type);

    return 0;
}