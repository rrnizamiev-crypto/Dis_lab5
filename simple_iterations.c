#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <locale.h>
#include "general.h"
#include "slae.h"
#include "simple_iterations.h"
#include "errors.h"

#define MAX_SIZE 20 // размер слау
#define MAX_ITERATIONS 1000 //максимальное количество итераций
#define EPS_DETERMINANT 1e-10 //точность определения определителя
#define EPS_SINGULAR 1e-12 //нулевой элемент


// метод простых итераций
Error simple_iteration_method(SystemData *system, double *solution,
                               double epsilon, int *iterations) {
    int size = system->size;
    double *temp_solution = create_vector(size);
    double max_error;
    if (temp_solution == NULL) return ERROR_MEMORY;

    *iterations = 0;

    while (*iterations < MAX_ITERATIONS) {


        for (int i = 0; i < size; i++) {
            double sum = system->vector[i];
            for (int j = 0; j < size; j++) {
                if (i != j) sum -= system->matrix[i][j] * solution[j];
                //full_sum += system->matrix[i][j] * solution[j];
            }
            temp_solution[i] = sum / system->matrix[i][i];
            // Вычитаем диагональный элемент и прибавляем свободный член
            //temp_solution[i] = solution[i] + (system->vector[i] - full_sum) / system->matrix[i][i];

            double error = fabs(temp_solution[i] - solution[i]);
            if (error > max_error) max_error = error;
        }


        memcpy(solution, temp_solution, size * sizeof(double));
        /*функция копирует указанное количество символов из объекта
        во втором аргументе в объект в первом аргументе.
        После всех рассчетов копирует все значения из temp_solution
        в solution.
         + функция может принимать указатели на объекты любых типов
         - результат неопределен, если объекты хранятся в памяти
         с перекрытием (т.е. имеют общие части) - в таком случае лучше
         использовать функцию memcore
        */
        (*iterations)++;

        if (max_error < epsilon) {
            free(temp_solution);
            return SUCCESS;
        }
    }

    free(temp_solution);
    return ERROR_NO_CONVERGENCE;
}

