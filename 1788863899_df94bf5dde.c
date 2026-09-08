#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
    int used;
} Object;

Object objects[MAX_OBJECTS];

Object* get_object(int id) {
    if (id < 0 || id >= MAX_OBJECTS) return NULL;
    if (!objects[id].used) {
        objects[id].data = rand();
        objects[id].used = 1;
    }
    return &objects[id];
}

void free_object(int id) {
    if (id >= 0 && id < MAX_OBJECTS) objects[id].used = 0;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)();
    void (*destroy)();
} Factory;

void create_object() {
    int id = rand() % MAX_OBJECTS;
    Object* obj = get_object(id);
    if (obj) printf("Created object with id %d, data %d\n", id, obj->data);
}

void destroy_object() {
    int id = rand() % MAX_OBJECTS;
    free_object(id);
    printf("Destroyed object with id %d\n", id);
}

Factory factory = {
    .create = create_object,
    .destroy = destroy_object
};

int main() {
    srand(time(NULL));
    factory.create();
    factory.destroy();
    return 0;
}