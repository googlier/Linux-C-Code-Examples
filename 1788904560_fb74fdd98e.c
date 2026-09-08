#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.instance) {
        instance.data = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

void setData(Singleton* instance, int data) {
    instance->data = data;
}

int getData(Singleton* instance) {
    return instance->data;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Initial data: %d\n", getData(instance));
    setData(instance, 42);
    printf("Updated data: %d\n", getData(instance));
    return 0;
}