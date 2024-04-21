#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "column.h"

#define MAX_ROWS 1000
#define MAX_COLS 10
#define MAX_COL_NAME_LEN 50
#define MAX_CELL_LEN 100
#define REALOC_SIZE 256

//ouvrir fichier csv
int maint (){
    FILE *file = fopen("/Users/maxence/CLionProjects/CDataframe/titanic.csv", "r");
    if (file == NULL) {
        printf("Impossible d'ouvrir le fichier.\n");
        return 1;
    }
    // Lire et traiter les données du fichier CSV ici

    fclose(file);
    return 0;
}



