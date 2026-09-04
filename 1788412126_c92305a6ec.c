#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 5

typedef struct {
    int data;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_index = 0;

Object* create_object(int data) {
    if (object_index >= MAX_OBJECTS) {
        printf("Object pool is full\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->data = data;
    object_pool[object_index++] = obj;
    return obj;
}

Object* get_object(int data) {
    for (int i = 0; i < object_index; i++) {
        if (object_pool[i]->data == data) {
            return object_pool[i];
        }
    }
    return create_object(data);
}

void destroy_object(Object* obj) {
    for (int i = 0; i < object_index; i++) {
        if (object_pool[i] == obj) {
            object_pool[i] = object_pool[--object_index];
            break;
        }
    }
    free(obj);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        Object* obj = get_object(rand() % 10);
        printf("Object data: %d\n", obj->data);
        destroy_object(obj);
    }

    for (int i = 0; i < object_index; i++) {
        free(object_pool[i]);
    }

    return 0;
}