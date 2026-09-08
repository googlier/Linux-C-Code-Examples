#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();
    printf("Singleton data: %d\n", singleton1->data);
    printf("Singleton data: %d\n", singleton2->data);
    return 0;
}