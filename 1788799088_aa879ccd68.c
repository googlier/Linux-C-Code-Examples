#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton *clone() {
        struct Singleton *s = malloc(sizeof(struct Singleton));
        s->data = instance->data;
        return s;
    }
    void setData(int d) {
        instance->data = d;
    }
    int getData() {
        return instance->data;
    }
};

struct Singleton *Singleton_getInstance() {
    if (instance == NULL) {
        instance = malloc(sizeof(struct Singleton));
        instance->data = 0;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    struct Singleton *s = Singleton_getInstance();
    s->setData(rand() % 100);
    printf("Data: %d\n", s->getData());
    struct Singleton *s2 = s->clone();
    printf("Cloned Data: %d\n", s2->getData());
    free(s);
    free(s2);
    return 0;
}