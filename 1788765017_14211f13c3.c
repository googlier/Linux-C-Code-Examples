#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
    struct Singleton* getInstance();
    void setValue(int v);
    int getValue();
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = 0;
    }
    return instance;
}

void Singleton::setValue(int v) {
    instance->value = v;
}

int Singleton::getValue() {
    return instance->value;
}

int main() {
    srand(time(0));
    struct Singleton* singleton = Singleton::getInstance();
    int randomValue = rand() % 100;
    singleton->setValue(randomValue);
    printf("Random Value: %d\n", singleton->getValue());
    return 0;
}