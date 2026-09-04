#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char* data;
    size_t length;
} String;

String* create_string(const char* str) {
    String* s = (String*)malloc(sizeof(String));
    s->length = strlen(str);
    s->data = (char*)malloc(s->length + 1);
    strcpy(s->data, str);
    return s;
}

void free_string(String* s) {
    free(s->data);
    free(s);
}

void reverse_string(String* s) {
    for (size_t i = 0; i < s->length / 2; i++) {
        char temp = s->data[i];
        s->data[i] = s->data[s->length - i - 1];
        s->data[s->length - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    size_t length = rand() % MAX_STR_LEN + 1;
    char* random_str = (char*)malloc(length);
    for (size_t i = 0; i < length; i++) {
        random_str[i] = 'a' + rand() % 26;
    }
    random_str[length - 1] = '\0';

    String* s = create_string(random_str);
    printf("Original string: %s\n", s->data);

    reverse_string(s);
    printf("Reversed string: %s\n", s->data);

    free_string(s);
    free(random_str);

    return 0;
}