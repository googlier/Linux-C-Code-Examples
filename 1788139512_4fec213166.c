```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define INSTANCE Singleton::getInstance()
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
        printf("Singleton Pattern\n");
    }
};

int main() {
    srand(time(0));
    int randomNumber = rand() % 5;
    if (randomNumber == 0) {
        INSTANCE->showMessage();
    } else {
        printf("No message\n");
    }
    return 0;
}
```