#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton() {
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

int main() {
    srand(time(0));
    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}