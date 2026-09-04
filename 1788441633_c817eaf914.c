#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()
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
        printf("Singleton instance created!\n");
    }
};
Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    int choice = rand() % 2;

    if (choice == 0) {
        Singleton* singleton = Singleton::getInstance();
        singleton->showMessage();
    } else {
        printf("No instance created.\n");
    }

    return 0;
}