#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE (Singleton::getInstance())

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
    ~Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Hello, World!\n");
    }
};

int main() {
    srand(time(NULL));
    int random_number = rand() % 10;
    if (random_number % 2 == 0) {
        SINGLETON_INSTANCE->showMessage();
    } else {
        printf("No message displayed\n");
    }
    return 0;
}