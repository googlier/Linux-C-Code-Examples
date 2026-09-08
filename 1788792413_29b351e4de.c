#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton* getInstance()
#define DELETE deleteInstance()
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
    static void deleteInstance() {
        if (instance != NULL) {
            delete instance;
            instance = NULL;
        }
    }
};

INSTANCE
DELETE

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;

    switch (choice) {
        case 1:
            printf("Hello, World!\n");
            break;
        case 2:
            printf("Goodbye, World!\n");
            break;
        case 3:
            printf("Random number: %d\n", rand());
            break;
    }

    DELETE
    return 0;
}