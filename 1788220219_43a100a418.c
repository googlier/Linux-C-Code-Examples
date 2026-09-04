#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* SingletonInstance = NULL;

int get_value(void) {
    return SingletonInstance->value;
}

void set_value(int val) {
    SingletonInstance->value = val;
}

Singleton* GetSingletonInstance(void) {
    if (SingletonInstance == NULL) {
        SingletonInstance = (Singleton*)malloc(sizeof(Singleton));
        SingletonInstance->value = 0;
        SingletonInstance->get_value = get_value;
        SingletonInstance->set_value = set_value;
    }
    return SingletonInstance;
}

// Problem: Generate and print a random number within a given range
int main() {
    srand(time(0)); // Seed for random number generation
    int min = 1;
    int max = 100;

    int random_number = min + rand() % (max - min + 1);
    GetSingletonInstance()->set_value(random_number);

    printf("Random Number: %d\n", GetSingletonInstance()->get_value());

    return 0;
}