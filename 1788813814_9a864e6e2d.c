#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = value;
    }
    return instance;
}

int main() {
    srand(time(0));
    int value = rand() % 100;

    struct Singleton* singleton = Singleton::getInstance(value);
    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}