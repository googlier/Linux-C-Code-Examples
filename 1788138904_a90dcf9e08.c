```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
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
    void doSomething() {
        printf("Doing something...\n");
    }
};
Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;

    switch (choice) {
        case 1:
            printf("Option 1 selected\n");
            break;
        case 2:
            printf("Option 2 selected\n");
            break;
        case 3:
            printf("Option 3 selected\n");
            Singleton* singleton = Singleton::getInstance();
            singleton->doSomething();
            break;
    }

    return 0;
}
```