#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;

    struct Singleton() {
        data = rand();
    }

    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy Pattern
void operation(int data) {
    printf("Data: %d\n", data);
}

void operationDecorator(int data, void (*func)(int)) {
    printf("Decorator: ");
    func(data);
}

// Adapter Pattern
struct OldSystem {
    void oldFunction(int data) {
        printf("Old System Data: %d\n", data);
    }
};

struct NewSystem {
    void newFunction(int data) {
        printf("New System Data: %d\n", data);
    }
};

struct NewSystemAdapter {
    OldSystem oldSys;

    void adaptFunction(int data) {
        oldSys.oldFunction(data);
    }
};

int main() {
    srand(time(NULL));

    // Singleton Pattern
    struct Singleton* singletonInstance = Singleton::getInstance();
    printf("Singleton Data: %d\n", singletonInstance->data);

    // Strategy Pattern
    void (*strategy)(int) = operation;
    operationDecorator(singletonInstance->data, strategy);

    // Adapter Pattern
    struct NewSystemAdapter adapter;
    adapter.adaptFunction(singletonInstance->data);

    return 0;
}