#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton(classname) \
class classname { \
private: \
    static classname* instance; \
    classname() {} \
public: \
    static classname* getInstance() { \
        if (instance == NULL) { \
            instance = new classname(); \
        } \
        return instance; \
    } \
    void doSomething() { \
        printf("Doing something\n"); \
    } \
}; \
classname* Singleton<classname>::instance = NULL;

Singleton(Logger)

int main() {
    srand(time(NULL));
    int num = rand() % 10 + 1;
    if (num > 5) {
        Logger::getInstance()->doSomething();
    }
    return 0;
}