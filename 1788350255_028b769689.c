#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define INSTANCE Singleton::getInstance()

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
    void doSomething() {
        printf("Singleton instance is doing something\n");
    }
};

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        INSTANCE->doSomething();
    } else {
        printf("Doing something else\n");
    }

    return 0;
}