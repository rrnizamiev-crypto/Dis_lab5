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
#include "memory.h"
#include "run_programm.h"

int main() {
    setlocale(LC_ALL, "rus");
    run_program();
    return 0;
}
