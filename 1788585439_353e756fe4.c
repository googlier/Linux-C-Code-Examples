#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Singleton& GetInstance() { static Singleton instance; return instance; }

class Singleton {
private:
    Singleton() {}
    Singleton(const Singleton&);
    Singleton& operator=(const Singleton&);
public:
    SingletonInstance
    void DoSomething() {
        printf("Doing something\n");
    }
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 2;
    if (randomNumber == 0) {
        Singleton::GetInstance().DoSomething();
    }
    return 0;
}