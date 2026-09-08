#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCE];
    static int created = 0;
    if (!created) {
        instance[0].value = rand() % 100;
        instance[0].count = 1;
        created = 1;
    } else {
        instance[0].count++;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Value: %d, Count: %d\n", singleton->value, singleton->count);
    return 0;
}