#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* factoryMethod(int type) {
    if (type == 1) {
        return malloc(sizeof(int));
    } else {
        return malloc(sizeof(char));
    }
}

int main() {
    srand(time(0));
    int choice = rand() % 2 + 1;
    void* obj = factoryMethod(choice);

    if (choice == 1) {
        int* intPtr = (int*)obj;
        *intPtr = rand() % MAX;
        printf("Random integer: %d\n", *intPtr);
        free(intPtr);
    } else {
        char* charPtr = (char*)obj;
        *charPtr = 'A' + rand() % 26;
        printf("Random character: %c\n", *charPtr);
        free(charPtr);
    }

    return 0;
}