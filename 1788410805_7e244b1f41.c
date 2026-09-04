#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* singleton1 = Singleton::getInstance();
    struct Singleton* singleton2 = Singleton::getInstance();

    printf("Singleton 1 value: %d\n", singleton1->value);
    printf("Singleton 2 value: %d\n", singleton2->value);

    if (singleton1 == singleton2) {
        printf("Both singletons point to the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    return 0;
}