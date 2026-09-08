#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = 0;
        instance.get_data = &Singleton_getData;
        instance.set_data = &Singleton_setData;
        initialized = 1;
    }
    return &instance;
}

int Singleton_getData(Singleton* instance) {
    return instance->data;
}

void Singleton_setData(Singleton* instance, int value) {
    instance->data = value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int randomValue = rand() % 100;
    singleton->set_data(singleton, randomValue);
    printf("Random Value: %d\n", singleton->get_data(singleton));
    return 0;
}