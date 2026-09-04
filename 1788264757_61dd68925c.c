#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instance[count].data = rand() % 100;
        count++;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    factory.create();
    return 0;
}