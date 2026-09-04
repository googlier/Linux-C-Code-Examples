#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* get_singleton_instance() {
    static Singleton instance = {0, 0};
    if (instance.get_data == 0) {
        instance.get_data = &instance.data;
        instance.data = rand() % 100;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*algorithm)(int);
} Strategy;

void algorithm_a(int num) {
    printf("Algorithm A: %d\n", num * num);
}

void algorithm_b(int num) {
    printf("Algorithm B: %d\n", num * 2);
}

Strategy* get_strategy(char* type) {
    if (strcmp(type, "A") == 0) {
        return (Strategy*)algorithm_a;
    } else {
        return (Strategy*)algorithm_b;
    }
}

int main() {
    srand(time(0));

    Singleton* singleton = get_singleton_instance();
    printf("Singleton Data: %d\n", *singleton->get_data);

    Strategy* strategy = get_strategy("A");
    strategy((int)(*singleton->get_data));

    strategy = get_strategy("B");
    strategy((int)(*singleton->get_data));

    return 0;
}