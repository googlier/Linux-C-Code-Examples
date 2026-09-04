#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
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
        printf("Singleton instance says: Hello!\n");
    }

private:
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
};

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 10;

    if (randomNumber < 5) {
        Singleton::getInstance()->showMessage();
    } else {
        printf("Random number is not less than 5\n");
    }

    return 0;
}