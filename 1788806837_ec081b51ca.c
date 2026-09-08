#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

static int instance_count = 0;
static void* instances[MAX_INSTANCES];

void* create_instance(void* (*create_func)(), void* arg) {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    instances[instance_count++] = create_func(arg);
    return instances[instance_count - 1];
}

void destroy_instance(void* instance) {
    int i;
    for (i = 0; i < instance_count; i++) {
        if (instances[i] == instance) {
            instances[i] = instances[--instance_count];
            break;
        }
    }
}

// Factory Design Pattern
typedef struct {
    void (*print)();
} Shape;

Shape* create_circle() {
    Shape* circle = (Shape*)malloc(sizeof(Shape));
    circle->print = () => printf("Circle\n");
    return circle;
}

Shape* create_square() {
    Shape* square = (Shape*)malloc(sizeof(Shape));
    square->print = () => printf("Square\n");
    return square;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy_a(Strategy* strategy) {
    strategy->execute = () => printf("Executing Strategy A\n");
}

void strategy_b(Strategy* strategy) {
    strategy->execute = () => printf("Executing Strategy B\n");
}

// Random Programming Problem: Generate a random shape and execute a random strategy

int main() {
    srand(time(NULL));

    Shape* shape;
    Strategy* strategy;

    int shape_choice = rand() % 2;
    int strategy_choice = rand() % 2;

    switch (shape_choice) {
        case 0:
            shape = create_circle();
            break;
        case 1:
            shape = create_square();
            break;
    }

    switch (strategy_choice) {
        case 0:
            strategy_a(strategy);
            break;
        case 1:
            strategy_b(strategy);
            break;
    }

    shape->print();
    strategy->execute();

    free(shape);

    return 0;
}