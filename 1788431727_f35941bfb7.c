#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonInstance static Singleton* instance = NULL
#define GetInstance() instance == NULL ? (instance = new Singleton()) : instance
#define DestroyInstance() delete instance; instance = NULL

class Singleton {
public:
    void DoSomething() {
        printf("Singleton is doing something.\n");
    }
private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(NULL));
    int choice = rand() % 3 + 1;

    if (choice == 1) {
        Singleton* singleton = GetInstance();
        singleton->DoSomething();
        DestroyInstance();
    } else if (choice == 2) {
        int number = rand() % 100;
        printf("Random number: %d\n", number);
    } else {
        char str[100];
        snprintf(str, sizeof(str), "Current time: %ld", time(NULL));
        printf("%s\n", str);
    }

    return 0;
}