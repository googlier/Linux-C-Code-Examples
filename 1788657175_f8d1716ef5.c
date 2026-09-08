#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int value;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* create_object() {
    if (object_count >= MAX_OBJECTS) {
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->value = rand() % 100;
    object_pool[object_count++] = obj;
    return obj;
}

Object* get_object(int index) {
    if (index < 0 || index >= object_count) {
        return NULL;
    }
    return object_pool[index];
}

// Problem: Implement a function to find the maximum value among the objects in the pool
int find_max_value() {
    if (object_count == 0) {
        return -1;
    }
    int max = object_pool[0]->value;
    for (int i = 1; i < object_count; i++) {
        if (object_pool[i]->value > max) {
            max = object_pool[i]->value;
        }
    }
    return max;
}

int main() {
    srand(time(NULL));

    Object* obj1 = create_object();
    Object* obj2 = create_object();
    Object* obj3 = create_object();

    printf("Object 1 Value: %d\n", obj1->value);
    printf("Object 2 Value: %d\n", obj2->value);
    printf("Object 3 Value: %d\n", obj3->value);

    int max_value = find_max_value();
    printf("Maximum Value in Pool: %d\n", max_value);

    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }

    return 0;
}