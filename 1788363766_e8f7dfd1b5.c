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
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].data = value;
        count++;
    }
    return &instance[0];
}

// Strategy Design Pattern
typedef struct {
    int (*execute)(int);
} Strategy;

int addOne(int value) {
    return value + 1;
}

int subtractOne(int value) {
    return value - 1;
}

Strategy* getStrategy(char* type) {
    if (strcmp(type, "add") == 0) {
        static Strategy strategy = {addOne};
        return &strategy;
    } else if (strcmp(type, "subtract") == 0) {
        static Strategy strategy = {subtractOne};
        return &strategy;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    Strategy* strategy = getStrategy("add");
    Singleton* instance = getInstance(value);

    printf("Original value: %d\n", instance->data);
    instance->data = strategy->execute(instance->data);
    printf("Modified value: %d\n", instance->data);

    return 0;
}