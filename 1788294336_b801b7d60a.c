#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;

    static struct Singleton* getInstance(int value) {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = value;
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

void useSingleton() {
    struct Singleton* s1 = Singleton::getInstance(10);
    struct Singleton* s2 = Singleton::getInstance(20);
    printf("Data in s1: %d\n", s1->data);
    printf("Data in s2: %d\n", s2->data);
    if (s1 == s2) {
        printf("s1 and s2 are the same instance\n");
    } else {
        printf("s1 and s2 are different instances\n");
    }
}

int main() {
    srand(time(NULL));
    useSingleton();
    return 0;
}