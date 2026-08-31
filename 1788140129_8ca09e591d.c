```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count < MAX_INSTANCES) {
        instances[count].data = rand();
        count++;
    }
    return instances;
}

// Factory Pattern
typedef struct {
    int (*createInstance)();
} Factory;

Factory* createFactory() {
    static Factory factory = {getInstance};
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = createFactory();
    Singleton* instance = factory->createInstance();

    printf("Random Data: %d\n", instance->data);

    return 0;
}
```