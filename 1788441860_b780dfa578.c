#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
    char name[20];
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int id, const char* name) {
    if (object_count >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = id;
    strcpy(obj->name, name);
    object_pool[object_count++] = obj;
    return obj;
}

void free_object(Object* obj) {
    for (int i = 0; i < object_count; i++) {
        if (object_pool[i] == obj) {
            free(object_pool[i]);
            object_pool[i] = NULL;
            object_count--;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 15; i++) {
        int id = rand() % 100;
        char name[20];
        sprintf(name, "Object%d", id);
        Object* obj = get_object(id, name);
        if (obj) {
            printf("Created object: %d, %s\n", obj->id, obj->name);
        }
    }

    for (int i = 0; i < object_count; i++) {
        if (object_pool[i]) {
            free_object(object_pool[i]);
        }
    }

    return 0;
}