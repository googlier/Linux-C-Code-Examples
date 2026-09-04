#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(void);
} Factory;

Factory factories[] = {
    { getInstance },
    { NULL }
};

int createInstance() {
    int index = rand() % 2;
    if (factories[index].create) {
        return factories[index].create()->value;
    }
    return -1;
}

int main() {
    srand(time(NULL));
    int randomValue = createInstance();
    printf("Random Value: %d\n", randomValue);
    return 0;
}