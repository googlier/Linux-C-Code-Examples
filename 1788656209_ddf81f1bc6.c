#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int newData) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = newData;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createObject() {
    struct Singleton* obj = getInstance(42);
    printf("Data: %d\n", obj->data);
}

Factory factory = {createObject};

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    factory.create();

    return 0;
}