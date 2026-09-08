#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int data;
    struct Singleton *getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton *)malloc(sizeof(struct Singleton));
            instance->data = rand() % 100;
        }
        return instance;
    }
    void printData() {
        printf("Data: %d\n", data);
    }
};

int main() {
    srand(time(NULL));
    struct Singleton *s1 = s1->getInstance();
    s1->printData();
    return 0;
}