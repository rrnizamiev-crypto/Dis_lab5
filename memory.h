#ifndef MEMORY_H_INCLUDED
#define MEMORY_H_INCLUDED

double** create_matrix(int size);
double* create_vector(int size);
int* create_int_vector(int size);
void free_system_data(SystemData *system);


#endif // MEMORY_H_INCLUDED
