#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    struct Singleton() { data = rand() % 100; }
    ~Singleton() {}
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new struct Singleton();
        }
        return instance;
    }
};
struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    struct Singleton* s1 = Singleton::getInstance();
    struct Singleton* s2 = Singleton::getInstance();

    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);

    return 0;
}