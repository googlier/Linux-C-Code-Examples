#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            if (instance == NULL) {
                return NULL;
            }
            instance->data = rand() % 100;
        }
        return instance;
    }
    void setData(int value) {
        instance->data = value;
    }
    int getData() {
        return instance->data;
    }
};

// Singleton Pattern Implementation
struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* singleton = getInstance();
    printf("Initial Data: %d\n", singleton->getData());

    int newData = rand() % 100;
    singleton->setData(newData);
    printf("Updated Data: %d\n", singleton->getData());

    return 0;
}