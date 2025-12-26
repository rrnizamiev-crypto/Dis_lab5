#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <locale.h>
#include "general.h"
#include "errors.h"
#include "memory.h"



// функции для работы с памятью
double** create_matrix(int size) {
    double **matrix = (double**)calloc(size, sizeof(double*));
    if (matrix == NULL) return NULL;

    for (int i = 0; i < size; i++) {
        matrix[i] = (double*)calloc(size, sizeof(double));
        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++) free(matrix[j]);
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

double* create_vector(int size) {
    return (double*)calloc(size, sizeof(double));

}

int* create_int_vector(int size) {
    return (int*)calloc(size, sizeof(int));
}
//очистка памяти
void free_system_data(SystemData *system) {
    if (system == NULL) return;

    if (system->matrix) {
        for (int i = 0; i < system->size; i++) free(system->matrix[i]);
        free(system->matrix);
    }
    if (system->vector) free(system->vector);
    if (system->initial) free(system->initial);
    if (system->row_order) free(system->row_order);
    if (system->col_order) free(system->col_order);
    free(system);
}
