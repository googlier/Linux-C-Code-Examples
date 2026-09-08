#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonInstance(classname) ((classname*)1)
#define Singleton(classname) \
    static classname* _instance = NULL; \
    classname* getInstance() { \
        if (_instance == NULL) { \
            _instance = new classname(); \
        } \
        return _instance; \
    }

class SingletonDemo {
public:
    void demoFunction() {
        printf("SingletonDemo instance created\n");
    }
    Singleton(SingletonDemo);
};

Singleton(SingletonDemo)

int main() {
    srand(time(NULL));
    int randomChoice = rand() % 2;
    if (randomChoice == 0) {
        SingletonDemo::getInstance()->demoFunction();
    } else {
        printf("No instance created\n");
    }
    return 0;
}