```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(cls) ((cls*)single_instance)

typedef struct {
    int data;
    void (*add)(struct Singleton*, int);
    void (*subtract)(struct Singleton*, int);
} Singleton;

Singleton* single_instance = NULL;

void add(Singleton* instance, int value) {
    instance->data += value;
}

void subtract(Singleton* instance, int value) {
    instance->data -= value;
}

Singleton* getInstance() {
    if (single_instance == NULL) {
        single_instance = (Singleton*)malloc(sizeof(Singleton));
        single_instance->data = 0;
        single_instance->add = add;
        single_instance->subtract = subtract;
    }
    return single_instance;
}

int main() {
    srand(time(0));
    int random_number = rand() % 100;

    Singleton* instance = getInstance();
    instance->add(instance, random_number);

    printf("Data: %d\n", instance->data);

    return 0;
}
```