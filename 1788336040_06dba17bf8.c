#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* get_instance(int value) {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCE) {
        instance.value = value;
        instance.instance_count++;
    }
    return &instance;
}

// Problem: Generate a program that creates a Singleton instance and assigns a random value between 1 and 100 to it. Each time the program is run, it should print the value of the Singleton instance.

int main() {
    srand(time(NULL));
    int random_value = rand() % 100 + 1;

    Singleton* singleton_instance = get_instance(random_value);
    printf("Singleton instance value: %d\n", singleton_instance->value);

    return 0;
}