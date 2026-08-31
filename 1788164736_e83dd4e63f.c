#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Singleton Pattern working correctly: Both instances are the same.\n");
    } else {
        printf("Singleton Pattern not working correctly.\n");
    }

    printf("Data in instance: %d\n", instance1->data);

    return 0;
}