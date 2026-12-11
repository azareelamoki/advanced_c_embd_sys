#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

int resize_buffer(int **buffer, size_t new_size)
{
    if (buffer == NULL) {
        printf("Invalid pointer\n");
        return -1;
    }

    if(new_size == 0) {
        printf("New size should be greater than 0\n");
        return -1;
    }

    if((SIZE_MAX / sizeof(int)) < new_size) {
        printf("New size should be under limit\n");
        return -1;
    }

    int *tmp = realloc(*buffer, new_size * sizeof(int));

    if (tmp != NULL) {
        *buffer = tmp;
        return 0;
    }
    return -1;
}

int main(void)
{
    int *tab = malloc(2 * sizeof(int));

    if (tab == NULL)
        return -1;
    
    int i = 0;

    tab[0] = 1;
    tab[1] = 2;
  
    if (resize_buffer(&tab, 4) == -1) {
        printf("reallocation failed !\n");
        free(tab);
        return -1;
    }
        
    tab[2] = 3;
    tab[3] = 4;

    while (i < 4)
    {
        printf("%d\n", tab[i]);
        i++;
    }
    free(tab);
    return 0;
}