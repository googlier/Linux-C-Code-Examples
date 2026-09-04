#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void* SingletonGetInstance() {
    static void* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(void));
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        void* instance1 = SingletonGetInstance();
        void* instance2 = SingletonGetInstance();

        if (instance1 == instance2) {
            printf("Singleton works correctly.\n");
        } else {
            printf("Singleton failed.\n");
        }
    } else {
        int array[5] = {1, 2, 3, 4, 5};
        int* reversedArray = (int*)malloc(5 * sizeof(int));

        for (int i = 0; i < 5; i++) {
            reversedArray[i] = array[4 - i];
        }

        for (int i = 0; i < 5; i++) {
            printf("%d ", reversedArray[i]);
        }
        printf("\n");

        free(reversedArray);
    }

    return 0;
}