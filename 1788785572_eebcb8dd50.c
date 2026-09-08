#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));

    struct Singleton* instance1 = getInstance();
    struct Singleton* instance2 = getInstance();

    printf("Value from instance1: %d\n", instance1->value);
    printf("Value from instance2: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }

    return 0;
}