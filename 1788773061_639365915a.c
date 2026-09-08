#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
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
        printf("Singleton is doing something\n");
    }
};
Singleton* Singleton::instance = NULL;

// Problem: Generate and print 10 random numbers between 1 and 100

int main() {
    srand(time(NULL));
    Singleton* singleton = Singleton::getInstance();
    singleton->doSomething();

    for (int i = 0; i < 10; i++) {
        int random_number = rand() % 100 + 1;
        printf("%d\n", random_number);
    }

    return 0;
}