#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
typedef struct Singleton {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int instancesCreated = 0;

    if (instancesCreated < MAX_INSTANCE) {
        instance[instancesCreated].value = rand() % 100;
        instance[instancesCreated].count = 1;
        instancesCreated++;
    } else {
        instance[0].count++;
    }

    return instance;
}

int main() {
    srand(time(0));
    Singleton* s1 = getInstance();
    Singleton* s2 = getInstance();

    printf("Instance 1 Value: %d\n", s1->value);
    printf("Instance 2 Value: %d\n", s2->value);
    printf("Instance 1 Count: %d\n", s1->count);
    printf("Instance 2 Count: %d\n", s2->count);

    return 0;
}