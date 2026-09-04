#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::GetInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* GetInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void PrintMessage() {
        printf("Singleton Instance\n");
    }
};

int main() {
    srand(time(0));
    int randomNumber = rand() % 10 + 1;
    if (randomNumber % 2 == 0) {
        INSTANCE->PrintMessage();
    }
    return 0;
}