```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Factory Pattern
typedef struct {
    int (*create)();
} Factory;

Factory createFactory() {
    Factory f;
    f.create = getInstance;
    return f;
}

int main() {
    srand(time(NULL));
    Factory factory = createFactory();
    Singleton* instance = factory.create();
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}
```