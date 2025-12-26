#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <locale.h>
#include "general.h"
#include "slae.h"
#include "simple_iterations.h"
#include "seidel.h"
#include "errors.h"
#include "memory.h"

#define MAX_SIZE 20 // размер слау
#define MAX_ITERATIONS 1000 //максимальное количество итераций
#define EPS_DETERMINANT 1e-10 //точность определения определителя
#define EPS_SINGULAR 1e-12 //нулевой элемент


// функция для обмена строк в матрице
void swap_rows(double **matrix, double *vector, int row1, int row2, int size) {
    if (row1 == row2) return;

    // обмен строк в матрице
    double *temp_row = matrix[row1];
    matrix[row1] = matrix[row2];
    matrix[row2] = temp_row;

    // обмен элементов в векторе
    if (vector != NULL) {
        double temp_val = vector[row1];
        vector[row1] = vector[row2];
        vector[row2] = temp_val;
    }
}

// функция для обмена столбцов в матрице
void swap_columns(double **matrix, int col1, int col2, int size) {
    if (col1 == col2) return;

    for (int i = 0; i < size; i++) {
        double temp = matrix[i][col1];
        matrix[i][col1] = matrix[i][col2];
        matrix[i][col2] = temp;
    }
}

// вычисление определителя методом гаусса
double calculate_determinant(double **matrix, int size) {
    double det = 1.0;
    double **temp_matrix = create_matrix(size);
    if (temp_matrix == NULL) return 0.0;

    // копируем матрицу
    for (int i = 0; i < size; i++) {
        memcpy(temp_matrix[i], matrix[i], size * sizeof(double));
    }

    for (int i = 0; i < size; i++) {
        // поиск максимального элемента в столбце
        int max_row = i;
        double max_val = fabs(temp_matrix[i][i]);

        for (int k = i + 1; k < size; k++) {
            if (fabs(temp_matrix[k][i]) > max_val) {
                max_val = fabs(temp_matrix[k][i]);
                max_row = k;
            }
        }

        if (max_val < EPS_SINGULAR) {
            // матрица вырождена
            for (int i = 0; i < size; i++) free(temp_matrix[i]);
            free(temp_matrix);
            return 0.0;
        }

        if (max_row != i) {
            // меняем строки местами
            swap_rows(temp_matrix, NULL, i, max_row, size);
            det *= -1; // при перестановке строк определитель меняет знак
        }

        det *= temp_matrix[i][i];

        // приводим к треугольному виду
        for (int k = i + 1; k < size; k++) {
            double factor = temp_matrix[k][i] / temp_matrix[i][i];
            for (int j = i + 1; j < size; j++) {
                temp_matrix[k][j] -= factor * temp_matrix[i][j];
            }
        }
    }

    // освобождаем временную матрицу
    for (int i = 0; i < size; i++) free(temp_matrix[i]);
    free(temp_matrix);

    return det;
}

// проверка диагонального преобладания
int has_diagonal_dominance(double **matrix, int size) {
    for (int i = 0; i < size; i++) {
        double sum = 0.0;
        for (int j = 0; j < size; j++) {
            if (i != j) sum += fabs(matrix[i][j]);
        }
        if (fabs(matrix[i][i]) <= sum) return 0; // нет диагонального преобладания
    }
    return 1; // есть диагональное преобладание
}

// функция для обмена элементов в начальном приближении
void swap_initial_elements(double *initial, int i, int j) {
    if (i == j) return;
    double temp = initial[i];
    initial[i] = initial[j];
    initial[j] = temp;
}

// приведение системы к виду с диагональным преобладанием
Error rearrange_system(SystemData *system) {
    int size = system->size;

    // инициализируем порядок строк и столбцов
    for (int i = 0; i < size; i++) {
        system->row_order[i] = i;
        system->col_order[i] = i;
    }

    // пытаемся улучшить диагональное преобладание
    for (int i = 0; i < size; i++) {
        // находим максимальный элемент в подматрице (от i до size-1)
        int max_row = i;
        int max_col = i;
        double max_val = fabs(system->matrix[i][i]);

        // ищем максимальный элемент в подматрице [i..size-1][i..size-1]
        for (int row = i; row < size; row++) {
            for (int col = i; col < size; col++) {
                double current_val = fabs(system->matrix[row][col]);
                if (current_val > max_val) {
                    max_val = current_val;
                    max_row = row;
                    max_col = col;
                }
            }
        }

        // если максимальный элемент не на диагонали - делаем перестановки
        if (max_row != i || max_col != i) {
            // меняем строки, если нужно
            if (max_row != i) {
                // меняем строки местами
                swap_rows(system->matrix, system->vector, i, max_row, size);

                // обновляем порядок строк
                int temp = system->row_order[i];
                system->row_order[i] = system->row_order[max_row];
                system->row_order[max_row] = temp;

                system->is_rearranged = 1;
            }

            // меняем столбцы, если нужно
            if (max_col != i) {
                // меняем столбцы местами
                swap_columns(system->matrix, i, max_col, size);

                // меняем начальное приближение (если оно существует)
                if (system->initial != NULL) {
                    double temp_initial = system->initial[i];
                    system->initial[i] = system->initial[max_col];
                    system->initial[max_col] = temp_initial;
                }

                // обновляем порядок столбцов
                int temp = system->col_order[i];
                system->col_order[i] = system->col_order[max_col];
                system->col_order[max_col] = temp;

                system->is_rearranged = 1;
            }
        }

        // После перестановки, оставшаяся часть матрицы (первые i строк и столбцов) не трогается
    }

    // Выводим преобразованную систему линейных уравнений
    printf("\nПреобразованная система уравнений:\n");
    for (int i = 0; i < size; i++) {
        printf("Уравнение %d: ", i + 1);
        for (int j = 0; j < size; j++) {
            printf("%+.3f*x%d ", system->matrix[i][j], j + 1);
        }
        printf("= %+.3f\n", system->vector[i]);
    }

    // Выводим измененный порядок переменных
    printf("\nПорядок переменных после перестановки: ");
    for (int i = 0; i < size; i++) {
        printf("x%d ", system->col_order[i] + 1);
    }
    printf("\n");

    // Выводим порядок уравнений
    printf("Порядок уравнений после перестановки: ");
    for (int i = 0; i < size; i++) {
        printf("Eq%d ", system->row_order[i] + 1);
    }
    printf("\n");

    return SUCCESS;
}
// восстановление исходного порядка переменных
void restore_original_order(SystemData *system, double *solution) {
    if (!system->is_rearranged || solution == NULL) return;

    int size = system->size;
    double *temp_solution = create_vector(size);
    if (temp_solution == NULL) return;

    // копируем решение в правильном порядке столбцов
    for (int i = 0; i < size; i++) {
        temp_solution[system->col_order[i]] = solution[i];
    }

    // копируем обратно
    memcpy(solution, temp_solution, size * sizeof(double));
    free(temp_solution);
}

// функции для работы с системой уравнений
Status read_from_file(SystemData *system, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) return ERROR_FILE;

    for (int i = 0; i < system->size; i++) {
        for (int j = 0; j < system->size; j++) {
            if (fscanf(file, "%lf", &system->matrix[i][j]) != 1) {
                fclose(file);
                return ERROR_FILE;
            }
        }
        if (fscanf(file, "%lf", &system->vector[i]) != 1) {
            fclose(file);
            return ERROR_FILE;
        }
    }

    fclose(file);
    return SUCCESS;
}
//ввод с клавиатуры
Status read_from_keyboard(SystemData *system) {
    printf("\nВведите коэффициенты системы:\n");

    for (int i = 0; i < system->size; i++) {
        printf("Уравнение %d:\n", i + 1);

        for (int j = 0; j < system->size; j++) {
            printf("  a%d%d = ", i + 1, j + 1);
            if (scanf("%lf", &system->matrix[i][j]) != 1) {
                clear_input_buffer();
                return ERROR_INPUT;
            }
        }

        printf("  b%d = ", i + 1);
        if (scanf("%lf", &system->vector[i]) != 1) {
            clear_input_buffer();
            return ERROR_INPUT;
        }
    }

    return SUCCES;
}
//вывод слау
void print_system(SystemData *system, double epsilon, FILE *output) {
    if (system == NULL || system->matrix == NULL || system->vector == NULL || system->initial == NULL) return;

    int size = system->size;

    fprintf(output, "\nИсходная система уравнений:\n");
    for (int i = 0; i < size; i++) {
        fprintf(output, "%.2f*x1", system->matrix[i][0]);
        for (int j = 1; j < size; j++) {
            fprintf(output, " %c %.2f*x%d",
                   system->matrix[i][j] >= 0 ? '+' : '-',
                   fabs(system->matrix[i][j]), j + 1);
        }
        fprintf(output, " = %.2f\n", system->vector[i]);
    }

    fprintf(output, "\nНачальное приближение: ");
    for (int i = 0; i < size; i++) {
        fprintf(output, "x%d=%.4f ", i + 1, system->initial[i]);
    }
    fprintf(output, "\nТочность: %g\n", epsilon);

    if (system->is_rearranged) {
        fprintf(output, "\nСистема была переупорядочена для обеспечения сходимости.\n");
    }
}


// Проверка на равенство всех коэффициентов системы
int check_equal_coefficients(SystemData *system) {
    if (system == NULL || system->matrix == NULL || system->vector == NULL) return 0;

    int size = system->size;
    double first_coeff = system->matrix[0][0];

    // Проверяем все коэффициенты матрицы на равенство
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (fabs(system->matrix[i][j] - first_coeff) > EPS_SINGULAR) {
                return 0; // коэффициенты не равны
            }
        }
    }

    // Проверяем свободные члены на равенство
    double first_vector = system->vector[0];
    for (int i = 1; i < size; i++) {
        if (fabs(system->vector[i] - first_vector) > EPS_SINGULAR) {
            return 0; // свободные члены не равны
        }
    }

    return 1; // все коэффициенты равны
}

// Проверка на линейность/нелинейность при равных коэффициентах
int check_linearity(SystemData *system) {
    if (system == NULL || system->matrix == NULL) return 0;


    double coeff = system->matrix[0][0];
    double free_term = system->vector[0];

    // Если коэффициент не равен 0 и свободный член тоже не равен 0,
    // проверяем не приводят ли уравнения к противоречию
    if (fabs(coeff) > EPS_SINGULAR && fabs(free_term) > EPS_SINGULAR) {
        return 1; // линейные уравнения
    }

    // Если коэффициент равен 0
    if (fabs(coeff) < EPS_SINGULAR) {
        // Если все коэффициенты 0 и свободный член тоже 0 - бесконечное множество решений
        if (fabs(free_term) < EPS_SINGULAR) {
            return 0; // нелинейно (тривиальное уравнение 0=0)
        }
        // Если коэффициенты 0, а свободный член не 0 - противоречие
        else {
            return -1; // система несовместна
        }
    }

    return 1; // по умолчанию считаем линейными
}





