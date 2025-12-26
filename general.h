#ifndef GENERAL_H_INCLUDED
#define GENERAL_H_INCLUDED


// структура для хранения перестановок
typedef struct {
    double **matrix;
    double *vector;
    double *initial;
    int *row_order;    // порядок строк после перестановок
    int *col_order;    // порядок столбцов после перестановок
    int size;
    double determinant;
    int is_rearranged; // флаг: была ли система переупорядочена
} SystemData;

double** create_matrix(int size);
double* create_vector(int size);
int* create_int_vector(int size);
void free_system_data(SystemData *system);
void clear_input_buffer();
double get_positive_double(const char *prompt);
int get_integer(const char *prompt, int min, int max);


#endif // GENERAL_H_INCLUDED
