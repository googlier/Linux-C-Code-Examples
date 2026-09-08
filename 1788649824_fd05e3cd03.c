#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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
};

Singleton* Singleton::instance = NULL;

// Strategy Pattern
class Strategy {
public:
    virtual void execute(int x, int y) = 0;
};

class AddStrategy : public Strategy {
public:
    void execute(int x, int y) override {
        printf("Result: %d\n", x + y);
    }
};

class SubtractStrategy : public Strategy {
public:
    void execute(int x, int y) override {
        printf("Result: %d\n", x - y);
    }
};

int main() {
    srand(time(NULL));
    int x = rand() % 100;
    int y = rand() % 100;
    Strategy* strategy = NULL;
    int choice = rand() % 2;
    if (choice == 0) {
        strategy = new AddStrategy();
    } else {
        strategy = new SubtractStrategy();
    }
    Singleton* singleton = Singleton::getInstance();
    printf("Random numbers: %d %d\n", x, y);
    strategy->execute(x, y);
    delete strategy;
    return 0;
}