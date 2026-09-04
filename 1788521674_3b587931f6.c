#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int value) {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->value = value;
    }
    return Singleton::instance;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    struct Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);

    struct Singleton* anotherSingleton = getInstance(0);
    printf("Another Singleton Value: %d\n", anotherSingleton->value);

    if (singleton == anotherSingleton) {
        printf("Both variables point to the same Singleton instance.\n");
    }

    return 0;
}