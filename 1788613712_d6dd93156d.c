#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    if (instance1 == instance2) {
        printf("Singleton pattern works: Both instances point to the same memory location\n");
    } else {
        printf("Singleton pattern fails\n");
    }

    printf("Instance value: %d\n", instance1->value);

    return 0;
}