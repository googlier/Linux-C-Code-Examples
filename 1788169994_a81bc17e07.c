#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_OBJECTS 10

typedef struct {
    int id;
} Object;

Object* object_pool[MAX_OBJECTS];
int object_count = 0;

Object* get_object() {
    if (object_count == MAX_OBJECTS) {
        printf("Object pool is full!\n");
        return NULL;
    }
    Object* obj = (Object*)malloc(sizeof(Object));
    obj->id = object_count + 1;
    object_pool[object_count++] = obj;
    return obj;
}

// Strategy Pattern
typedef void (*Operation)(int);

void operationA(int num) {
    printf("Operation A: %d\n", num);
}

void operationB(int num) {
    printf("Operation B: %d\n", num);
}

void execute_operation(Operation op, int num) {
    op(num);
}

int main() {
    srand(time(0));

    // Create objects using Singleton Pattern
    Object* obj1 = get_object();
    Object* obj2 = get_object();
    Object* obj3 = get_object();

    // Choose a random operation using Strategy Pattern
    Operation ops[2] = {operationA, operationB};
    int random_index = rand() % 2;
    execute_operation(ops[random_index], obj1->id);

    // Free allocated memory
    for (int i = 0; i < object_count; i++) {
        free(object_pool[i]);
    }

    return 0;
}