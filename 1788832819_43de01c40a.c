#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->data = rand() % 100;
    }
    return instance;
}

void displayData() {
    struct Singleton* s = getInstance();
    if (s != NULL) {
        printf("Data: %d\n", s->data);
    } else {
        printf("Instance not created\n");
    }
}

int main() {
    srand(time(NULL));
    displayData();
    displayData();
    return 0;
}