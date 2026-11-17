#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int **sensors_manager(int *s_values)
{
    if (s_values == NULL) return NULL;

    int **sensors = calloc(5, sizeof(int *));
    int idx = 0;
    bool err = false;

    if (sensors == NULL) {
        err = true;
        printf("Error appeared when allocating memory");
        return NULL;
    }

    for (int i = 0; i < 5; i++) {
        sensors[i] = malloc(sizeof(int));
        if (sensors[i] != NULL) {
            *sensors[i] = s_values[i];
        } else {
            err = true;
            idx = i;
            printf("Error appeared when allocating memory at index %d", idx);
            break;
        }
    }

    if (err == true) {
        for (int i = 0; i < idx; i++) {
            free(sensors[i]);
        }
        free(sensors);
        sensors = NULL;
        return sensors;
    }

    return sensors;
}

int main(void)
{
    int tab[5] = {5, 10, 15, 20, 25};
    int **sensors = sensors_manager(tab);

    if (sensors == NULL) return -1;

    for (int i = 0; i < 5; i++)
        printf("Sensor %d: %d°\n", i + 1, *sensors[i]);
        
    printf("\n");
    *sensors[2] = 30;

    for (int i = 0; i < 5; i++) {
        printf("Sensor %d: %d°\n", i + 1, *sensors[i]);
        free(sensors[i]);
    }
    free(sensors);
    sensors = NULL;
}