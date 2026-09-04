#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
#define GET_INSTANCE() (Singleton::getInstance())

class Singleton {
private:
    static Singleton* instance;
    static int instanceCount;

    Singleton() {}

public:
    static Singleton* getInstance() {
        if (instanceCount < MAX_INSTANCES) {
            instance = new Singleton();
            instanceCount++;
        }
        return instance;
    }

    void showMessage() {
        printf("Singleton instance\n");
    }
};

Singleton* Singleton::instance = nullptr;
int Singleton::instanceCount = 0;

int main() {
    srand(time(0));
    int randomNumber = rand() % 10;

    if (randomNumber % 2 == 0) {
        GET_INSTANCE()->showMessage();
    } else {
        printf("No message\n");
    }

    return 0;
}