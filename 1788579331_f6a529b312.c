#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *singleton_instance = NULL;
int instance_count = 0;

Singleton* get_singleton_instance() {
    if (instance_count < MAX_INSTANCE) {
        if (singleton_instance == NULL) {
            singleton_instance = (Singleton*)malloc(sizeof(Singleton));
            singleton_instance->data = rand() % 100;
        }
        instance_count++;
    }
    return singleton_instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(int);
} Strategy;

void operation_a(int value) {
    printf("Operation A: %d\n", value);
}

void operation_b(int value) {
    printf("Operation B: %d\n", value);
}

void operation_c(int value) {
    printf("Operation C: %d\n", value);
}

Strategy strategies[] = { {operation_a}, {operation_b}, {operation_c} };

void execute_strategy(int index, int value) {
    if (index >= 0 && index < 3) {
        strategies[index].operation(value);
    } else {
        printf("Invalid strategy index\n");
    }
}

int main() {
    srand(time(0));

    Singleton* instance = get_singleton_instance();
    printf("Singleton Data: %d\n", instance->data);

    int strategy_index = rand() % 3;
    int value = rand() % 100;

    execute_strategy(strategy_index, value);

    return 0;
}