#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE_COUNT 10

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[INSTANCE_COUNT];
    static int count = 0;
    if (count < INSTANCE_COUNT) {
        instance[count].data = value;
        count++;
    }
    return &instance[value % INSTANCE_COUNT];
}

// Factory Design Pattern
typedef struct {
    void (*create)();
} Factory;

void createSingleton() {
    Singleton* s = getInstance(rand());
    printf("Singleton created with data: %d\n", s->data);
}

Factory factory = {createSingleton};

int main() {
    srand(time(0));
    for (int i = 0; i < 15; i++) {
        factory.create();
    }
    return 0;
}