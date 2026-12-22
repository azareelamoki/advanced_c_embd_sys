#include "../dynamic_buffer.h"

/* T01 : Initialisation du buffer */
void T01(void)
{
    printf("T01 - Buffer initialization\n");

    DynamicBuffer buffer;

    int res = buffer_init(&buffer, 4);

    assert(res == 0);
    assert(buffer.data != NULL);
    assert(buffer.size == 0);
    assert(buffer.capacity == 4);

    buffer_free(&buffer);

    assert(buffer.data == NULL);
    assert(buffer.size == 0);
    assert(buffer.capacity == 0);

    printf("PASSED\n\n");
}

/* T02 : Première insertion */
void T02(void)
{
    printf("T02 - First insertion\n");

    DynamicBuffer buffer;

    assert(buffer_init(&buffer, 4) == 0);
    assert(buffer_push(&buffer, 6) == 0);

    assert(buffer.size == 1);
    assert(buffer.data[0] == 6);

    buffer_free(&buffer);

    printf("PASSED\n\n");
}

/* T03 : Remplissage du buffer */
void T03(void)
{
    printf("T03 - Filling the buffer\n");

    DynamicBuffer buffer;

    int expected[] = {6, 8, 10, 15};

    assert(buffer_init(&buffer, 4) == 0);

    for (size_t i = 0; i < 4; i++) {
        assert(buffer_push(&buffer, expected[i]) == 0);
    }

    assert(buffer.size == 4);
    assert(buffer.capacity == 4);

    for (size_t i = 0; i < 4; i++) {
        assert(buffer.data[i] == expected[i]);
    }

    buffer_free(&buffer);

    printf("PASSED\n\n");
}

/* T04 : Premier agrandissement */
void T04(void)
{
    printf("T04 - First reallocation\n");

    DynamicBuffer buffer;

    int expected[] = {6, 8, 10, 15, 17};

    assert(buffer_init(&buffer, 4) == 0);

    for (size_t i = 0; i < 5; i++) {
        assert(buffer_push(&buffer, expected[i]) == 0);
    }

    assert(buffer.size == 5);
    assert(buffer.capacity == 8);

    for (size_t i = 0; i < 5; i++) {
        assert(buffer.data[i] == expected[i]);
    }

    buffer_free(&buffer);

    printf("PASSED\n\n");
}

/* T05 : Plusieurs insertions et conservation des données */
void T05(void)
{
    printf("T05 - Multiple insertions and data preservation\n");

    DynamicBuffer buffer;

    int expected[] = {6, 8, 10, 15, 17, 19, 21, 22};

    assert(buffer_init(&buffer, 4) == 0);

    for (size_t i = 0; i < 8; i++) {
        assert(buffer_push(&buffer, expected[i]) == 0);
    }

    assert(buffer.size == 8);
    assert(buffer.capacity == 8);

    for (size_t i = 0; i < 8; i++) {
        assert(buffer.data[i] == expected[i]);
    }

    buffer_free(&buffer);

    printf("PASSED\n\n");
}

/* T06 : Initialisation avec une capacité nulle */
void T06(void)
{
    printf("T06 - Zero capacity initialization\n");

    DynamicBuffer buffer;

    int res = buffer_init(&buffer, 0);

    assert(res == -1);

    printf("PASSED\n\n");
}

/* T07 : Passage d'un pointeur NULL à buffer_push */
void T07(void)
{
    printf("T07 - NULL pointer protection\n");

    assert(buffer_push(NULL, 10) == -1);

    printf("PASSED\n\n");
}

/* T08 : Utilisation d'un buffer après libération */
void T08(void)
{
    printf("T08 - Push after buffer_free\n");

    DynamicBuffer buffer;

    assert(buffer_init(&buffer, 4) == 0);

    buffer_free(&buffer);

    assert(buffer_push(&buffer, 10) == -1);

    printf("PASSED\n\n");
}

/* T09 : Vérification d'un état incohérent */
void T09(void)
{
    printf("T09 - Invalid buffer state\n");

    DynamicBuffer buffer;

    assert(buffer_init(&buffer, 4) == 0);

    buffer.size = 5;

    assert(buffer_push(&buffer, 10) == -1);

    /* Restaurer un état valide avant la libération */
    buffer.size = 0;

    buffer_free(&buffer);

    printf("PASSED\n\n");
}

void T10(void)
{
    printf("T10 - Réallocation Successives\n");

    DynamicBuffer buffer;

    assert(buffer_init(&buffer, 2) == 0);
    int n = 1;
    for (int i = 0; i < 1000; i++) {
        assert(buffer_push(&buffer, n) == 0);
        n += 3;
    }

    assert(buffer.size == 1000);
    assert(buffer.capacity >= 1000);

    n = 1;
    for (int j = 0; j < 1000; j++) {
        assert(buffer.data[j] == n);
        n += 3;
    }

    buffer_free(&buffer);

    printf("PASSED\n\n");

}

void T11(void)
{
    printf("T11 - Arithmetic overflow protection\n");

    DynamicBuffer buffer;

    assert(buffer_init(&buffer, 4) == 0);

    int *original_data = buffer.data;

    size_t max_capacity = SIZE_MAX / sizeof(int);

    buffer.capacity = max_capacity / 2 + 1;
    buffer.size = buffer.capacity;

    assert(buffer_push(&buffer, 42) == -1);

    /* Vérifier que le buffer n'a pas été modifié */
    assert(buffer.data == original_data);
    assert(buffer.capacity == max_capacity / 2 + 1);
    assert(buffer.size == max_capacity / 2 + 1);

    buffer_free(&buffer);

    printf("PASSED\n\n");
}

void T12(void)
{
 printf("T12 - Libérations successives\n");

    DynamicBuffer buffer;

    assert(buffer_init(&buffer, 4) == 0);
    int n = 1;
    for (int i = 0; i < 1000; i++) {
        assert(buffer_push(&buffer, n) == 0);
        n += 3;
    }

    buffer_free(&buffer);
    buffer_free(&buffer);
    buffer_free(&buffer);
    buffer_free(&buffer);
    buffer_free(&buffer);
    
    assert(buffer.data == NULL);
    assert(buffer.size == 0);
    assert(buffer.capacity == 0);

    printf("PASSED\n\n");
}

int main(void)
{
    T01();
    T02();
    T03();
    T04();
    T05();
    T06();
    T07();
    T08();
    T09();
    T10();
    T11();
    T12();

    printf("================================\n");
    printf("ALL TESTS COMPLETED SUCCESSFULLY\n");
    printf("================================\n");

    return 0;
}
