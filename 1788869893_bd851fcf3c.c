#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define Singleton static_instance
#define SingletonType struct SingletonClass

SingletonType* Singleton;

struct SingletonClass {
    int value;
    struct SingletonClass* getInstance() {
        if (Singleton == NULL) {
            Singleton = (struct SingletonClass*)malloc(sizeof(struct SingletonClass));
            Singleton->value = rand() % 100;
        }
        return Singleton;
    }
};

int main() {
    srand(time(0));

    SingletonType* instance = Singleton->getInstance();
    printf("Singleton value: %d\n", instance->value);

    return 0;
}