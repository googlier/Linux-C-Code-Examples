#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 100
typedef struct {
    int id;
    int value;
} Object;

static Object* objects[MAX_OBJECTS];
static int object_count = 0;

Object* create_object(int value) {
    if (object_count >= MAX_OBJECTS) return NULL;
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = object_count;
    obj->value = value;
    objects[object_count++] = obj;
    return obj;
}

Object* get_object(int id) {
    if (id < 0 || id >= object_count) return NULL;
    return objects[id];
}

void destroy_object(int id) {
    if (id < 0 || id >= object_count) return;
    Object* obj = objects[id];
    free(obj);
    for (int i = id; i < object_count - 1; i++) {
        objects[i] = objects[i + 1];
    }
    object_count--;
}

int main() {
    srand(time(NULL));
    int num_objects = rand() % 10 + 1;
    printf("Creating %d objects...\n", num_objects);
    for (int i = 0; i < num_objects; i++) {
        Object* obj = create_object(rand() % 100);
        printf("Created object %d with value %d\n", obj->id, obj->value);
    }

    int destroy_id = rand() % num_objects;
    printf("Destroying object %d\n", destroy_id);
    destroy_object(destroy_id);

    printf("Getting object %d\n", destroy_id);
    Object* obj = get_object(destroy_id);
    if (obj == NULL) {
        printf("Object %d not found\n", destroy_id);
    } else {
        printf("Object %d still exists with value %d\n", obj->id, obj->value);
    }

    return 0;
}