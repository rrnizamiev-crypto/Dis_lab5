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
#include "run_programm.h"

#define MAX_SIZE 20 // размер слау
#define MAX_ITERATIONS 1000 //максимальное количество итераций
#define EPS_DETERMINANT 1e-10 //точность определения определителя
#define EPS_SINGULAR 1e-12 //нулевой элемент

void run_program() {
    SystemData *system = NULL;
    char filename[100];

    while (1) {
        printf("\n=== РЕШЕНИЕ СИСТЕМЫ ЛИНЕЙНЫХ УРАВНЕНИЙ ===\n");
        printf("1. Ввод с клавиатуры\n");
        printf("2. Ввод из файла\n");
        printf("0. Выход\n");

        int input_choice = get_integer("Выберите способ ввода: ", 0, 2);
        if (input_choice == 0) {
            printf("Завершение работы программы.\n");
            break;
        }

        // освобождаем предыдущие данные
        if (system) {
            free_system_data(system);
            system = NULL;
        }

        // получаем размер системы
        int system_size = get_integer("Введите размер системы (1-20): ", 1, MAX_SIZE);

        // создаем структуру системы
        system = (SystemData*)calloc(1, sizeof(SystemData));
        if (!system) {
            printf("Ошибка выделения памяти!\n");
            continue;
        }

        system->size = system_size;
        system->is_rearranged = 0;

        // создаем массивы
        system->matrix = create_matrix(system_size);
        system->vector = create_vector(system_size);
        system->initial = create_vector(system_size);
        system->row_order = create_int_vector(system_size);
        system->col_order = create_int_vector(system_size);

        if (!system->matrix || !system->vector || !system->initial ||
            !system->row_order || !system->col_order) {
            printf("Ошибка выделения памяти!\n");
            free_system_data(system);
            system = NULL;
            continue;
        }

        // читаем систему уравнений
        Status read_status;
        if (input_choice == 1) {
            read_status = read_from_keyboard(system);
        } else {
            printf("Введите имя файла: ");
            clear_input_buffer();
            fgets(filename, sizeof(filename), stdin);
            filename[strcspn(filename, "\n")] = '\0';
            read_status = read_from_file(system, filename);
        }

        if (read_status != SUCCES) {
            printf("Ошибка при чтении системы уравнений!\n");
            free_system_data(system);
            system = NULL;
            continue;
        }

        // получаем точность
        double epsilon = get_positive_double("Введите точность вычислений: ");

        // получаем начальное приближение
        printf("\nВведите начальное приближение:\n");
        for (int i = 0; i < system_size; i++) {
            printf("x%d[0] = ", i + 1);
            if (scanf("%lf", &system->initial[i]) != 1) {
                clear_input_buffer();
                i--;
            }
        }

        // выводим систему
        print_system(system, epsilon, stdout);

        // цикл выбора метода решения
        while (1) {
            printf("\nВыберите метод решения:\n");
            printf("1. Метод простых итераций\n");
            printf("2. Метод Зейделя\n");
            printf("3. Оба метода\n");
            printf("0. Вернуться к выбору ввода\n");

            int method_choice = get_integer("Ваш выбор: ", 0, 3);
            if (method_choice == 0) break;

            // решаем систему
            solve_system_and_display(system, epsilon, method_choice);

            if (method_choice != 3) {
                printf("\nВыберите дальнейшее действие:\n");
                printf("1. Решить другую систему\n");
                printf("2. Попробовать другой метод для этой системы\n");
                printf("0. Выйти из программы\n");

                int action = get_integer("Ваш выбор: ", 0, 2);
                clear_input_buffer();

                if (action == 0) {
                    if (system) free_system_data(system);
                    return;
                }
                if (action == 1) break;
                // если action == 2, остаемся в цикле выбора метода
            } else {
                // после выполнения обоих методов ждем нажатия Enter
                clear_input_buffer();
            }
        }
    }

    // освобождение памяти перед выходом
    if (system) free_system_data(system);
}
