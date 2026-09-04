#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void display() {
        printf("Singleton Instance\n");
    }

private:
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;

    static Singleton* instance;
};

Singleton* Singleton::instance = NULL;

// Problem: Generate and print N random numbers between 1 and 100
int main() {
    srand(time(NULL));
    int N = 10;
    printf("Random numbers between 1 and 100:\n");
    for (int i = 0; i < N; i++) {
        printf("%d ", rand() % 100 + 1);
    }
    printf("\n");
    INSTANCE->display();
    return 0;
}