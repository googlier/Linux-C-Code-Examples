#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = 0;
        }
        return instance;
    }

    void setData(int data) {
        instance->data = data;
    }

    int getData() {
        return instance->data;
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int randomData = rand() % 100;

    Singleton* singletonInstance = Singleton::getInstance();
    singletonInstance->setData(randomData);

    printf("Random Data: %d\n", singletonInstance->getData());

    return 0;
}