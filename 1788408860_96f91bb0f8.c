#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton *getInstance()
#define DESTRUCTOR ~Singleton()
#define PRIVATE static
#define PROTECTED

class Singleton {
    private:
        static Singleton* instance;
        Singleton() {}
    public:
        INSTANCE {
            if (instance == NULL) {
                instance = new Singleton();
            }
            return instance;
        }
        DESTRUCTOR {
            delete instance;
            instance = NULL;
        }
        void display() {
            printf("Singleton instance\n");
        }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    if (rand() % 2 == 0) {
        INSTANCE->display();
    } else {
        PROTECTED display() {
            printf("Protected display\n");
        }
        display();
    }
    return 0;
}