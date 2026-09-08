#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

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
    void (*create)(void);
} Factory;

void createInstance() {
    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
}

Factory factory = {createInstance};

int main() {
    srand(time(NULL));

    // Observer Design Pattern
    void (*observer)(int);
    void registerObserver(void (*o)(int)) {
        observer = o;
    }

    void notify(int value) {
        if (observer) {
            observer(value);
        }
    }

    registerObserver([](int value) {
        printf("Observer received value: %d\n", value);
    });

    // Strategy Design Pattern
    typedef struct {
        int (*execute)(int, int);
    } Strategy;

    Strategy add = { (int (*)(int, int)) (int a, int b) { return a + b; } };
    Strategy subtract = { (int (*)(int, int)) (int a, int b) { return a - b; } };

    int num1 = rand() % 10;
    int num2 = rand() % 10;

    int result = add.execute(num1, num2);
    notify(result);

    result = subtract.execute(num1, num2);
    notify(result);

    // Factory Usage
    factory.create();

    return 0;
}