#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass Singleton
typedef struct SingletonClass Singleton;

struct SingletonClass {
    int value;
    static Singleton* instance;
};

Singleton* Singleton::instance = NULL;

Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    Singleton* singleton1 = Singleton::getInstance();
    Singleton* singleton2 = Singleton::getInstance();

    printf("Value in singleton1: %d\n", singleton1->value);
    printf("Value in singleton2: %d\n", singleton2->value);

    if (singleton1 == singleton2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Different instances\n");
    }

    free(singleton1);
    return 0;
}