#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 5

typedef struct {
    int id;
    char data[100];
} Object;

Object* object_pool[MAX_OBJECTS];
int pool_index = 0;

Object* get_object() {
    if (pool_index >= MAX_OBJECTS) {
        return NULL;
    }
    return object_pool[pool_index++];
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operation_A(int value) {
    printf("Operation A: %d\n", value * 2);
}

void operation_B(int value) {
    printf("Operation B: %d\n", value * 3);
}

Strategy strategies[] = {
    {operation_A},
    {operation_B}
};

int strategy_index = 0;

void set_strategy(Strategy* strategy) {
    strategy_index = (strategy_index + 1) % 2;
    strategies[strategy_index].operation = strategy->operation;
}

void execute_strategy(int value) {
    strategies[strategy_index].operation(value);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_OBJECTS; i++) {
        object_pool[i] = (Object*)malloc(sizeof(Object));
        object_pool[i]->id = i;
    }

    Object* obj = get_object();
    if (obj != NULL) {
        printf("Object ID: %d\n", obj->id);
    }

    Strategy strategy = {operation_A};
    set_strategy(&strategy);
    execute_strategy(5);

    set_strategy(&strategy);
    execute_strategy(5);

    for (int i = 0; i < MAX_OBJECTS; i++) {
        free(object_pool[i]);
    }

    return 0;
}