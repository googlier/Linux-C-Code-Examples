#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[MAX_INSTANCES];
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count].data = value;
        instance_count++;
    }
    return &instance[instance_count - 1];
}

// Factory Design Pattern
typedef struct {
    void (*create)(int);
} Factory;

void create_instance(int value) {
    Singleton* instance = getInstance(value);
    printf("Instance created with data: %d\n", instance->data);
}

Factory factory = {create_instance};

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void execute_strategy(int value) {
    printf("Executing strategy with value: %d\n", value);
}

Strategy strategy = {execute_strategy};

// Decorator Design Pattern
typedef struct {
    int value;
    void (*display)(struct Decorator*);
} Decorator;

void display_decorator(struct Decorator* decorator) {
    printf("Decorator value: %d\n", decorator->value);
}

void decorate(Decorator* decorator, int value) {
    decorator->value = value;
    decorator->display(decorator);
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    // Using Singleton Pattern
    Singleton* instance = getInstance(random_value);
    printf("Singleton data: %d\n", instance->data);

    // Using Factory Pattern
    factory.create(random_value);

    // Using Strategy Pattern
    strategy.execute(random_value);

    // Using Decorator Pattern
    Decorator decorator = {0, display_decorator};
    decorate(&decorator, random_value);

    return 0;
}