#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonClass(class_name) \
    class_name() {} \
    class_name(const class_name&) = delete; \
    class_name& operator=(const class_name&) = delete; \
    static class_name& getInstance() { \
        static class_name instance; \
        return instance; \
    } \
    void method() { \
        printf("Method of " #class_name " called\n"); \
    }

SingletonClass(Singleton)

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    if (random_number < 50) {
        Singleton::getInstance().method();
    } else {
        printf("Random number is %d, not calling method\n", random_number);
    }
    return 0;
}