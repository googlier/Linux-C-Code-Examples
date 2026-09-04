#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory design pattern
typedef struct {
    void (*create)(int);
    void (*print)(int);
} Factory;

void Factory_create(Factory* f, int value) {
    f->value = value;
}

void Factory_print(Factory* f) {
    printf("Value: %d\n", f->value);
}

Factory createFactory(int value) {
    Factory f;
    f.create = Factory_create;
    f.print = Factory_print;
    f.create(&f, value);
    return f;
}

int main() {
    srand(time(NULL));

    // Generate a random number between 1 and 100
    int randomValue = rand() % 100 + 1;

    // Use Singleton pattern to store the random number
    Singleton* singleton = getInstance();
    singleton->value = randomValue;

    // Use Factory pattern to create and print the random number
    Factory factory = createFactory(randomValue);
    factory.print(&factory);

    return 0;
}