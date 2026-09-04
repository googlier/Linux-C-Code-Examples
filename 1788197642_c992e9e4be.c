#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int created = 0;

    if(created < MAX_INSTANCE) {
        instance.value = rand() % 100;
        created++;
    }

    return &instance;
}

int main() {
    srand(time(0));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance 1 Value: %d\n", instance1->value);
    printf("Instance 2 Value: %d\n", instance2->value);

    return 0;
}