#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance();
};

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(0));
    struct Singleton* s1 = Singleton::getInstance();
    struct Singleton* s2 = Singleton::getInstance();
    printf("Data from s1: %d\n", s1->data);
    printf("Data from s2: %d\n", s2->data);
    if (s1 == s2) {
        printf("Both s1 and s2 point to the same instance\n");
    } else {
        printf("Error: s1 and s2 point to different instances\n");
    }
    return 0;
}