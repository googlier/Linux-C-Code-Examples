#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getSingleton() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Method Design Pattern
typedef struct Creator {
    virtual Singleton* createSingleton() = 0;
} Creator;

typedef struct ConcreteCreator : public Creator {
    Singleton* createSingleton() override {
        return getSingleton();
    }
} ConcreteCreator;

int main() {
    srand(time(0));
    ConcreteCreator creator;
    Singleton* singleton1 = creator.createSingleton();
    Singleton* singleton2 = creator.createSingleton();
    printf("Singleton Value: %d\n", singleton1->value);
    printf("Are both instances the same? %s\n", (singleton1 == singleton2) ? "Yes" : "No");
    return 0;
}