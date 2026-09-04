#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
#define SingletonClassName_GetInstance() SingletonClassName::GetInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* GetInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
    void DoSomething() {
        printf("Singleton instance doing something.\n");
    }
};

Singleton* Singleton::instance = nullptr;

// Problem: Implement a function to generate and print a random number between 1 and 100

void GenerateAndPrintRandomNumber() {
    srand(time(0));
    int randomNumber = rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
}

int main() {
    SingletonClassName_GetInstance()->DoSomething();
    GenerateAndPrintRandomNumber();
    return 0;
}