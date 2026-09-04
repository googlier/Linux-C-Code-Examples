#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance(void (*createInstance)()) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = createInstance();
    }
    return instance;
}

void CreateRandomNumber() {
    static int created = 0;
    if (!created) {
        srand(time(NULL));
        printf("Random number: %d\n", rand());
        created = 1;
    }
}

int main() {
    void* instance = SingletonGetInstance(&CreateRandomNumber);
    return 0;
}