#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        Singleton::instance->data = rand() % 100;
    }
    return Singleton::instance;
}

void freeInstance() {
    if (Singleton::instance != NULL) {
        free(Singleton::instance);
        Singleton::instance = NULL;
    }
}

int main() {
    srand(time(0));
    struct Singleton* singleton = getInstance();
    printf("Random data: %d\n", singleton->data);
    freeInstance();
    return 0;
}