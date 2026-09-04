#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }

    int getData() {
        return data;
    }

    void setData(int value) {
        data = value;
    }

    ~Singleton() {
        free(instance);
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Data in Singleton: %d\n", singleton->getData());

    int newValue = rand() % 100;
    singleton->setData(newValue);
    printf("Updated Data in Singleton: %d\n", singleton->getData());

    return 0;
}