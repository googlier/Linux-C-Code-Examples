#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass struct Singleton
SingletonClass {
    int value;
    SingletonClass* instance;
};

SingletonClass* getInstance() {
    static SingletonClass instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    SingletonClass* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}