#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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
    
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    printf("Singleton data: %d\n", singleton1->data);
    printf("Singleton data: %d\n", singleton2->data);

    if (singleton1 == singleton2) {
        printf("Both variables point to the same instance.\n");
    } else {
        printf("Different instances.\n");
    }

    return 0;
}