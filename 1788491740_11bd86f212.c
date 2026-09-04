#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* Singleton::getInstance() {
    static Singleton instance;
    return &instance;
}

class Singleton {
private:
    Singleton() {}
    Singleton(const Singleton&) = delete;
    Singleton& operator=(const Singleton&) = delete;
public:
    static void* getInstance();
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    if (choice == 0) {
        Singleton* instance = (Singleton*)Singleton::getInstance();
        printf("Singleton instance created\n");
    } else {
        printf("Singleton instance not created\n");
    }
    return 0;
}