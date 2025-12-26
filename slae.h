#ifndef SLAE_H_INCLUDED
#define SLAE_H_INCLUDED
#include "errors.h"

void swap_rows(double **matrix, double *vector, int row1, int row2, int size);
void swap_columns(double **matrix, int col1, int col2, int size);
double calculate_determinant(double **matrix, int size);
int has_diagonal_dominance(double **matrix, int size);
void swap_initial_elements(double *initial, int i, int j);
Error rearrange_system(SystemData *system);
void restore_original_order(SystemData *system, double *solution);
Status read_from_file(SystemData *system, const char *filename);
Status read_from_keyboard(SystemData *system);
void print_system(SystemData *system, double epsilon, FILE *output);
Error simple_iteration_method(SystemData *system, double *solution,
                               double epsilon, int *iterations);
Error seidel_method(SystemData *system, double *solution,
                     double epsilon, int *iterations);
int check_equal_coefficients(SystemData *system);
int check_linearity(SystemData *system);
void solve_system_and_display(SystemData *system, double epsilon, int method_choice);
void run_program();

#endif // SLAE_H_INCLUDED
