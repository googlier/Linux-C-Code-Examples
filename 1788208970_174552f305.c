#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* get_instance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.get_value = &get_value;
        instance.set_value = &set_value;
        initialized = 1;
    }
    return &instance;
}

int get_value() {
    return get_instance()->value;
}

void set_value(int val) {
    get_instance()->value = val;
}

// Problem: Implement a function to generate a random number between two given integers
int generate_random(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(NULL));
    int min = 10;
    int max = 20;
    int random_number = generate_random(min, max);
    printf("Random number between %d and %d is: %d\n", min, max, random_number);
    return 0;
}