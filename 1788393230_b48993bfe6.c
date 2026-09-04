#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton() { data = rand() % 100; }
};

struct Singleton* Singleton::instance = nullptr;

struct Singleton* getInstance() {
    if (Singleton::instance == nullptr) {
        Singleton::instance = new Singleton();
    }
    return Singleton::instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    struct Singleton* s2 = getInstance();
    printf("Data: %d\n", s1->data);
    printf("Data: %d\n", s2->data);
    if (s1 == s2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }
    return 0;
}