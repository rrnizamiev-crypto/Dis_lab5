#ifndef ERRORS_H_INCLUDED
#define ERRORS_H_INCLUDED

typedef enum {
    SUCCES, //успешно
    ERROR_MEMORY, //ошибка выделения памяти
    ERROR_FILE, //ошибка работы с файлом
    ERROR_INPUT, //ошибка ввода данных

} Status;

typedef enum {
    SUCCESS, //успешно
    ERROR_SIZE, //некорректный размер системы
    ERROR_ZERO_DIAGONAL, //нулевой диагональный элемент
    ERROR_NO_CONVERGENCE, //метод не сошелся за максимальное число итераций
    ERROR_SINGULAR_MATRIX, //матрица вырождена, определитель равен нулю
    ERROR_NO_SOLUTION //система не имеет решений
} Error;


#endif // ERRORS_H_INCLUDED
