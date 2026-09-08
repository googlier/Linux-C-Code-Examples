#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            // Strategy Pattern Example: Sorting Algorithm
            int arr[5] = {5, 3, 1, 4, 2};
            int n = sizeof(arr) / sizeof(arr[0]);
            for (int i = 0; i < n - 1; i++) {
                for (int j = 0; j < n - i - 1; j++) {
                    if (arr[j] > arr[j + 1]) {
                        int temp = arr[j];
                        arr[j] = arr[j + 1];
                        arr[j + 1] = temp;
                    }
                }
            }
            for (int i = 0; i < n; i++) {
                printf("%d ", arr[i]);
            }
            break;
        case 1:
            // Singleton Pattern Example: Counter
            static int counter = 0;
            printf("Counter: %d\n", ++counter);
            break;
        case 2:
            // Factory Pattern Example: Shape Creation
            int shapeType = rand() % 2;
            void (*draw)();
            if (shapeType == 0) {
                draw = drawCircle;
            } else {
                draw = drawSquare;
            }
            draw();
            break;
        default:
            printf("Unknown choice\n");
            break;
    }

    return 0;
}

void drawCircle() {
    printf("Drawing a Circle\n");
}

void drawSquare() {
    printf("Drawing a Square\n");
}