#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void operation() {
        printf("Singleton operation\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        SINGLETON_INSTANCE->operation();
    } else {
        printf("No operation\n");
    }

    return 0;
}