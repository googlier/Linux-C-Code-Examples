#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton

class SingletonClassName {
private:
    static SingletonClassName* instance;

    SingletonClassName() {}

public:
    static SingletonClassName* getInstance() {
        if (instance == NULL) {
            instance = new SingletonClassName();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello, Singleton!\n");
    }
};

SingletonClassName* SingletonClassName::instance = NULL;

// Problem: Implement a function to shuffle an array of integers in place using Fisher-Yates shuffle algorithm

void shuffleArray(int arr[], int n) {
    srand(time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

int main() {
    int arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int n = sizeof(arr) / sizeof(arr[0]);

    shuffleArray(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    SingletonClassName* singleton = SingletonClassName::getInstance();
    singleton->showMessage();

    return 0;
}