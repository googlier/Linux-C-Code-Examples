#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int (*getData)();
    void (*setData)(int);
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance[MAX_INSTANCE];
    static int count = 0;
    if (count < MAX_INSTANCE) {
        instance[count].data = data;
        instance[count].getData = &getData;
        instance[count].setData = &setData;
        count++;
    }
    return instance;
}

int getData(Singleton* self) {
    return self->data;
}

void setData(Singleton* self, int data) {
    self->data = data;
}

int main() {
    srand(time(0));

    int initialData = rand() % 100;
    Singleton* singletonInstance = getInstance(initialData);

    printf("Initial Data: %d\n", singletonInstance->getData(singletonInstance));

    int newData = rand() % 100;
    singletonInstance->setData(singletonInstance, newData);

    printf("Updated Data: %d\n", singletonInstance->getData(singletonInstance));

    return 0;
}