#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton() { data = rand() % 100; }
};
struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (Singleton::instance == NULL) {
        Singleton::instance = new Singleton();
    }
    return Singleton::instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = getInstance();
    printf("Data in Singleton: %d\n", s1->data);
    struct Singleton* s2 = getInstance();
    printf("Data in Singleton: %d\n", s2->data);
    if (s1 == s2) {
        printf("Same instance\n");
    } else {
        printf("Different instances\n");
    }
    return 0;
}