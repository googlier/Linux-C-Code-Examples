#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define MAX_VALUE 100

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int initialized = 0;

    if (!initialized) {
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance[i].value = rand() % MAX_VALUE;
            instance[i].instance_count = 0;
        }
        initialized = 1;
    }

    instance[0].instance_count++;
    return &instance[0];
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->value);

    return 0;
}