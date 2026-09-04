#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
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

private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(NULL));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            Singleton::getInstance()->showMessage();
            break;
        case 1:
            printf("Performing operation A\n");
            break;
        case 2:
            printf("Performing operation B\n");
            break;
    }

    return 0;
}