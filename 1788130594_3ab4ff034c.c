```
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
class Singleton {
private:
    static Singleton* instance;
    int data[SIZE];
    Singleton() {
        srand(time(0));
        for(int i = 0; i < SIZE; i++) {
            data[i] = rand() % 100;
        }
    }
public:
    static Singleton* getInstance() {
        if(instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void displayData() {
        for(int i = 0; i < SIZE; i++) {
            printf("%d ", data[i]);
        }
        printf("\n");
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    Singleton* singleton = Singleton::getInstance();
    singleton->displayData();
    return 0;
}
```