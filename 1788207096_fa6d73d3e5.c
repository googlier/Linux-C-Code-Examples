#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCES) {
        instance.instance_count++;
        instance.value = rand() % 100;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Singleton 1 Value: %d\n", s1->value);
    printf("Singleton 2 Value: %d\n", s2->value);

    return 0;
}