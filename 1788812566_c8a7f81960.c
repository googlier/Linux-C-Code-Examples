#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()
class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    INSTANCE {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void doSomething() {
        printf("Singleton is doing something.\n");
    }
};
Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    int randomChoice = rand() % 2;

    if (randomChoice == 0) {
        INSTANCE->doSomething();
    } else {
        printf("Random choice was 1, no action taken.\n");
    }

    return 0;
}