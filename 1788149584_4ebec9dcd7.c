#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_OBJECTS 10

typedef struct {
    int value;
} Object;

Object* object[MAX_OBJECTS];
int object_count = 0;

Object* get_object(int value) {
    for (int i = 0; i < object_count; i++) {
        if (object[i]->value == value) {
            return object[i];
        }
    }
    if (object_count < MAX_OBJECTS) {
        object[object_count] = (Object*)malloc(sizeof(Object));
        object[object_count]->value = value;
        object_count++;
        return object[object_count - 1];
    }
    return NULL;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy_a(int value) {
    printf("Executing strategy A with value: %d\n", value);
}

void strategy_b(int value) {
    printf("Executing strategy B with value: %d\n", value);
}

Strategy strategies[] = { {strategy_a}, {strategy_b} };
int strategy_count = 2;

void execute_strategy(int value, int strategy_index) {
    if (strategy_index >= 0 && strategy_index < strategy_count) {
        strategies[strategy_index].execute(value);
    }
}

int main() {
    srand(time(NULL));

    int value = rand() % 100;
    Object* obj = get_object(value);
    printf("Object value: %d\n", obj->value);

    int strategy_index = rand() % strategy_count;
    execute_strategy(value, strategy_index);

    for (int i = 0; i < object_count; i++) {
        free(object[i]);
    }

    return 0;
}