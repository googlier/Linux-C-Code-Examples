#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
private:
    Singleton() {}
    ~Singleton() {}
    SINGLETON_INSTANCE;

public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello, I am the Singleton instance!\n");
    }
};

int main() {
    srand(time(0));
    int randomValue = rand() % 2;
    if (randomValue == 0) {
        Singleton* s = Singleton::getInstance();
        s->showMessage();
    } else {
        printf("No Singleton instance created.\n");
    }
    return 0;
}