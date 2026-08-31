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
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->value = rand() % 100;
    }
    return Singleton::instance;
}

void destroyInstance() {
    if (Singleton::instance != NULL) {
        free(Singleton::instance);
        Singleton::instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    destroyInstance();
    return 0;
}