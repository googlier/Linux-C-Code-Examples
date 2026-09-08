#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->value = rand() % 100;
        }
        return instance;
    }

    void setValue(int v) {
        value = v;
    }

    int getValue() {
        return value;
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Value: %d\n", singleton->getValue());
    singleton->setValue(50);
    printf("Updated Singleton Value: %d\n", singleton->getValue());
    return 0;
}