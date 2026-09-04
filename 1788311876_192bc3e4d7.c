#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance() { \
    static Singleton* instance = NULL; \
    if (instance == NULL) { \
        instance = new Singleton(); \
    } \
    return instance; \
}

class Singleton {
private:
    INSTANCE
    Singleton() {}
    ~Singleton() {}
public:
    void doSomething() {
        printf("Doing something\n");
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    
    if (choice == 0) {
        Singleton* instance = Singleton::getInstance();
        instance->doSomething();
    } else {
        printf("No action taken\n");
    }
    
    return 0;
}