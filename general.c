#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <locale.h>
#include "general.h"
#include "errors.h"
#include "memory.h"

//очистка буфера
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
//проверка на корректный ввод точности
double get_positive_double(const char *prompt) {
    double value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%lf", &value) == 1 && value > 0) return value;
        printf("ќшибка! ¬ведите положительное число.\n");
        clear_input_buffer();
    }
}
//проверка на корректный ввод размера слау
int get_integer(const char *prompt, int min, int max) {
    int value;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &value) == 1 && value >= min && value <= max) return value;
        printf("ќшибка! ¬ведите число от %d до %d.\n", min, max);
        clear_input_buffer();
    }
}
