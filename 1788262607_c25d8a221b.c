#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(0));
    int choice = rand() % 3 + 1;

    switch(choice) {
        case 1:
            printf("Implementing Singleton Pattern\n");
            // Singleton Pattern Implementation
            static int instance = 0;
            if (instance == 0) {
                printf("Instance created\n");
                instance = 1;
            } else {
                printf("Instance already exists\n");
            }
            break;
        case 2:
            printf("Implementing Observer Pattern\n");
            // Observer Pattern Implementation
            int observers[5] = {0};
            int count = 0;

            void addObserver(int observer) {
                if (count < 5) {
                    observers[count++] = observer;
                    printf("Observer %d added\n", observer);
                } else {
                    printf("Observer list is full\n");
                }
            }

            void notifyObservers() {
                for (int i = 0; i < count; i++) {
                    printf("Notifying Observer %d\n", observers[i]);
                }
            }

            addObserver(1);
            addObserver(2);
            notifyObservers();
            break;
        case 3:
            printf("Implementing Factory Pattern\n");
            // Factory Pattern Implementation
            enum ShapeType {CIRCLE, SQUARE, RECTANGLE};

            struct Shape {
                void (*draw)(void);
            };

            void drawCircle(void) {
                printf("Drawing Circle\n");
            }

            void drawSquare(void) {
                printf("Drawing Square\n");
            }

            void drawRectangle(void) {
                printf("Drawing Rectangle\n");
            }

            struct Shape* createShape(enum ShapeType type) {
                struct Shape* shape = (struct Shape*)malloc(sizeof(struct Shape));
                switch(type) {
                    case CIRCLE:
                        shape->draw = drawCircle;
                        break;
                    case SQUARE:
                        shape->draw = drawSquare;
                        break;
                    case RECTANGLE:
                        shape->draw = drawRectangle;
                        break;
                    default:
                        shape->draw = NULL;
                        break;
                }
                return shape;
            }

            struct Shape* circle = createShape(CIRCLE);
            if (circle != NULL) {
                circle->draw();
                free(circle);
            }
            break;
        default:
            printf("Invalid choice\n");
            break;
    }

    return 0;
}