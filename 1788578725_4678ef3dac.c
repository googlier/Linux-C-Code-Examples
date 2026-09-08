#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int count = 0;
    if (count < MAX_INSTANCES) {
        count++;
        instance.instance = &instance;
    }
    return instance.instance;
}

void setData(Singleton* s, int data) {
    s->data = data;
}

int getData(Singleton* s) {
    return s->data;
}

int main() {
    srand(time(0));
    Singleton* s = getInstance();
    setData(s, rand() % 100);
    printf("Data: %d\n", getData(s));
    return 0;
}