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
} \
private: \
    Singleton() {} \
    Singleton(const Singleton&) {} \
    Singleton& operator=(const Singleton&) {}

class Singleton {
public:
    INSTANCE
    void print() {
        printf("Singleton instance\n");
    }
};

int main() {
    srand(time(NULL));
    int num = rand() % 2 + 1;

    if (num == 1) {
        getInstance()->print();
    } else {
        printf("No instance\n");
    }

    return 0;
}