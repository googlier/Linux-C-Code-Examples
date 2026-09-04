#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton::getInstance()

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
    void showMessage() {
        printf("Singleton Pattern Example\n");
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 3;
    
    switch (choice) {
        case 0:
            SINGLETON_INSTANCE->showMessage();
            break;
        case 1:
            printf("Factory Pattern Example\n");
            break;
        case 2:
            printf("Observer Pattern Example\n");
            break;
    }
    return 0;
}