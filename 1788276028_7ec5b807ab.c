#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton::getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = new Singleton();
    }
    return instance;
}

Singleton::Singleton() {
    srand(time(NULL));
}

int Singleton::generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    Singleton* singleton = (Singleton*)Singleton::getInstance();
    int randomNumber = singleton->generateRandomNumber(1, 100);
    printf("Random Number: %d\n", randomNumber);
    return 0;
}