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
};
Singleton* Singleton::instance = NULL;

// Strategy Design Pattern
typedef void (*Strategy)();

void strategyA() {
    printf("Executing Strategy A\n");
}

void strategyB() {
    printf("Executing Strategy B\n");
}

Strategy getStrategy(int choice) {
    if (choice == 1) {
        return strategyA;
    } else if (choice == 2) {
        return strategyB;
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;
    Strategy strategy = getStrategy(choice);
    if (strategy) {
        strategy();
    } else {
        printf("Invalid choice\n");
    }
    return 0;
}