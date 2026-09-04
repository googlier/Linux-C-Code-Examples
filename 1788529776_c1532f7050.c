#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        Singleton::instance->value = rand() % 100;
    }
    return Singleton::instance;
}

int main() {
    srand(time(NULL));

    struct Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    struct Singleton* singleton2 = getInstance();
    printf("Singleton Value: %d\n", singleton2->value);

    if (singleton == singleton2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }

    return 0;
}