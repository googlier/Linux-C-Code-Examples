#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* _instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (_instance == NULL) {
            _instance = new Singleton();
        }
        return _instance;
    }

    void showMessage() {
        printf("Hello, Singleton!\n");
    }

private:
    Singleton() {}
    ~Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    return 0;
}