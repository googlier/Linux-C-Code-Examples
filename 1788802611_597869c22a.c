#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

void* SingletonGetInstance(void (*initFunc)(void)) {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = initFunc();
    }
    return instance;
}

void InitSingleton(void) {
    // Initialization logic here
}

int GenerateRandomNumber() {
    srand(time(NULL));
    return rand() % MAX_NUM;
}

int main() {
    int* randomNumber = (int*)SingletonGetInstance(InitSingleton);
    *randomNumber = GenerateRandomNumber();
    printf("Random Number: %d\n", *randomNumber);
    return 0;
}