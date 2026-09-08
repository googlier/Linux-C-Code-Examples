#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* Singleton::getInstance(int newData) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = newData;
    }
    return instance;
}

void displayData() {
    struct Singleton* singleton = Singleton::getInstance(42);
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    Singleton::getInstance(randomNumber);
    displayData();
    return 0;
}