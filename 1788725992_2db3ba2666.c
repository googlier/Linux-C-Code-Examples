#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

// Strategy Design Pattern
typedef void (*Strategy)();

void strategy1() {
    printf("Executing strategy 1\n");
}

void strategy2() {
    printf("Executing strategy 2\n");
}

void context(Strategy strategy) {
    strategy();
}

int main() {
    srand(time(0));

    // Singleton Usage
    struct Singleton* singleton = getInstance(rand() % 100);
    printf("Singleton value: %d\n", singleton->value);

    // Strategy Usage
    int choice = rand() % 2;
    if (choice == 0) {
        context(strategy1);
    } else {
        context(strategy2);
    }

    return 0;
}