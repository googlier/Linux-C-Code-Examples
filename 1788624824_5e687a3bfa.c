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
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(int data) {
    getInstance()->data = data;
}

int getData() {
    return getInstance()->data;
}

// Observer Design Pattern
struct Observer {
    void (*update)(int);
};

void notifyObservers(int data) {
    struct Observer* observer = (struct Observer*)malloc(sizeof(struct Observer));
    observer->update = (void (*)(int))getData;
    observer->update(data);
    free(observer);
}

// Main function
int main() {
    srand(time(0));
    int randomData = rand() % 100;
    setData(randomData);
    notifyObservers(randomData);
    return 0;
}