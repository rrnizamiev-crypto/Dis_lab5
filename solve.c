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
#include "solve.h"

#define MAX_SIZE 20 // размер слау
#define MAX_ITERATIONS 1000 //максимальное количество итераций
#define EPS_DETERMINANT 1e-10 //точность определения определителя
#define EPS_SINGULAR 1e-12 //нулевой элемент




void solve_system_and_display(SystemData *system, double epsilon, int method_choice) {
    if (system == NULL || system->matrix == NULL || system->vector == NULL || system->initial == NULL) {
        printf("Ошибка: система не инициализирована!\n");
        return;
    }

    FILE *output_file = fopen("result.txt", "a");
    if (output_file) {
        fprintf(output_file, "\n=== РЕЗУЛЬТАТЫ РЕШЕНИЯ СЛАУ ===\n");
        print_system(system, epsilon, output_file);
    } else {
        printf("Не удалось открыть файл для записи результатов.\n");
    }

    // Проверяем равенство коэффициентов
    if (check_equal_coefficients(system)) {
        printf("\nВсе коэффициенты системы равны!\n");
        int linearity = check_linearity(system);

        if (output_file) {
            fprintf(output_file, "\nВсе коэффициенты системы равны!\n");
        }

        if (linearity == 0) {
            // Нелинейно: бесконечное множество решений
            printf("Система имеет бесконечное множество решений (уравнения линейно зависимы).\n");
            if (output_file) {
                fprintf(output_file, "Система имеет бесконечное множество решений (уравнения линейно зависимы).\n");
            }

            // Выводим общее решение
            printf("\nОбщее решение (в параметрической форме):\n");
            printf("x1 = t\n");
            for (int i = 2; i <= system->size; i++) {
                printf("x%d = t\n", i);
            }
            printf("где t - любое действительное число.\n");

            if (output_file) {
                fprintf(output_file, "\nОбщее решение (в параметрической форме):\n");
                fprintf(output_file, "x1 = t\n");
                for (int i = 2; i <= system->size; i++) {
                    fprintf(output_file, "x%d = t\n", i);
                }
                fprintf(output_file, "где t - любое действительное число.\n");
            }

            if (output_file) fclose(output_file);
            return;
        }
        else if (linearity == -1) {
            // Система несовместна
            printf("Система не имеет решений (противоречие).\n");
            if (output_file) {
                fprintf(output_file, "Система не имеет решений (противоречие).\n");
            }
            if (output_file) fclose(output_file);
            return;
        }
        else {
            // Линейно: решаем как обычное уравнение
            printf("Уравнения линейны. Решаем как обычную систему...\n");
            if (output_file) {
                fprintf(output_file, "Уравнения линейны. Решаем как обычную систему...\n");
            }
        }
    }

    // Вычисляем определитель
    system->determinant = calculate_determinant(system->matrix, system->size);
    printf("\nОпределитель матрицы: %.10e\n", system->determinant);

    if (fabs(system->determinant) < EPS_DETERMINANT) {
        printf("Внимание: определитель близок к нулю! Система может быть вырожденной.\n");
    }

    // Проверяем диагональное преобладание
    if (!has_diagonal_dominance(system->matrix, system->size)) {
        printf("Внимание: система не имеет диагонального преобладания!\n");
        printf("Сходимость итерационных методов может быть медленной или отсутствовать.\n");

        // Пытаемся переупорядочить систему
        Error rearrange_status = rearrange_system(system);
        if (rearrange_status == SUCCESS && system->is_rearranged) {
            printf("Система была автоматически переупорядочена для улучшения сходимости.\n");

            // Повторно проверяем определитель
            system->determinant = calculate_determinant(system->matrix, system->size);
            printf("Определитель после переупорядочивания: %.10e\n", system->determinant);

            if (fabs(system->determinant) < EPS_DETERMINANT) {
                printf("Ошибка: система остается вырожденной после переупорядочивания.\n");
                printf("Решение системы невозможно.\n");
                if (output_file) fclose(output_file);
                return;
            }
        }
    } else {
        printf("Система имеет диагональное преобладание - сходимость гарантирована.\n");
    }

    if (method_choice == 1 || method_choice == 3) {
        printf("\n--- Метод простых итераций ---\n");
        double *solution = create_vector(system->size);
        if (solution == NULL) {
            printf("Ошибка выделения памяти для решения!\n");
            if (output_file) fclose(output_file);
            return;
        }
        memcpy(solution, system->initial, system->size * sizeof(double));

        int iterations;
        Error status = simple_iteration_method(system, solution, epsilon, &iterations);

        if (status == SUCCESS) {
            printf("Успешно за %d итераций:\n", iterations);

            // Восстанавливаем исходный порядок переменных
            restore_original_order(system, solution);

            for (int i = 0; i < system->size; i++) {
                printf("x%d = %.10f\n", i + 1, solution[i]);
            }
            if (output_file) {
                fprintf(output_file, "\nМетод простых итераций: %d итераций\n", iterations);
                for (int i = 0; i < system->size; i++) {
                    fprintf(output_file, "x%d = %.10f\n", i + 1, solution[i]);
                }
            }
        } else if (status == ERROR_NO_CONVERGENCE) {
            printf("Не сошелся за %d итераций\n", MAX_ITERATIONS);
            if (output_file) fprintf(output_file, "\nМетод простых итераций: не сошелся\n");
        } else {
            printf("Ошибка при выполнении метода простых итераций.\n");
        }

        free(solution);
    }

    if (method_choice == 2 || method_choice == 3) {
        printf("\n--- Метод Зейделя ---\n");
        double *solution = create_vector(system->size);
        if (solution == NULL) {
            printf("Ошибка выделения памяти для решения!\n");
            if (output_file) fclose(output_file);
            return;
        }
        memcpy(solution, system->initial, system->size * sizeof(double));

        int iterations;
        Error status = seidel_method(system, solution, epsilon, &iterations);

        if (status == SUCCESS) {
            printf("Успешно за %d итераций:\n", iterations);

            // Восстанавливаем исходный порядок переменных
            restore_original_order(system, solution);

            for (int i = 0; i < system->size; i++) {
                printf("x%d = %.10f\n", i + 1, solution[i]);
            }
            if (output_file) {
                fprintf(output_file, "\nМетод Зейделя: %d итераций\n", iterations);
                for (int i = 0; i < system->size; i++) {
                    fprintf(output_file, "x%d = %.10f\n", i + 1, solution[i]);
                }
            }
        } else if (status == ERROR_NO_CONVERGENCE) {
            printf("Не сошелся за %d итераций\n", MAX_ITERATIONS);
            if (output_file) fprintf(output_file, "\nМетод Зейделя: не сошелся\n");
        } else {
            printf("Ошибка при выполнении метода Зейделя.\n");
        }

        free(solution);
    }

    if (output_file) {
        fprintf(output_file, "\nОпределитель матрицы: %.10e\n", system->determinant);
        if (system->is_rearranged) {
            fprintf(output_file, "Система была переупорядочена для обеспечения сходимости.\n");
        }
        fprintf(output_file, "========================================\n");
        fclose(output_file);
        printf("\nРезультаты сохранены в файл 'result.txt'\n");
    }

    printf("\nНажмите Enter для продолжения...");
    clear_input_buffer();
    getchar();
}
