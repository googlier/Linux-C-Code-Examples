#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton() {
        data = rand() % 100;
    }
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

void printData() {
    struct Singleton* singleton = Singleton::getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    printData();
    return 0;
}