#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void*);
    void (*set_data)(void*, int);
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance = {0, NULL, NULL};
    static int initialized = 0;
    if (!initialized) {
        instance.get_data = (int (*)(void*))(&SingletonGetData);
        instance.set_data = (void (*)(void*, int))(&SingletonSetData);
        initialized = 1;
    }
    return &instance;
}

int SingletonGetData(void* instance) {
    return ((Singleton*)instance)->data;
}

void SingletonSetData(void* instance, int value) {
    ((Singleton*)instance)->data = value;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Singleton* instance = SingletonGetInstance();
    instance->set_data(instance, random_value);

    printf("Random value: %d\n", instance->get_data(instance));

    return 0;
}