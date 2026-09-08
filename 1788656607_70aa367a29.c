#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation in C
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

void setData(Singleton *s, int data) {
    s->data = data;
}

int getData(Singleton *s) {
    return s->data;
}

int main() {
    srand(time(NULL));
    Singleton *s1 = getInstance();
    setData(s1, rand() % 100);

    Singleton *s2 = getInstance();
    printf("Data from Singleton instance: %d\n", getData(s2));

    if (s1 == s2) {
        printf("Both pointers point to the same instance\n");
    } else {
        printf("Both pointers do not point to the same instance\n");
    }

    return 0;
}