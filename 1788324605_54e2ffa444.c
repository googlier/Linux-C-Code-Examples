#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.instance) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}