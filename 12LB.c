#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <stdbool.h>

void print_bytes(const void *ptr, size_t size, const char *label)
{
    const unsigned char *bytes = (const unsigned char *)ptr;
    printf("%s (%zu байт): ", label, size);
    for (size_t i = 0; i < size; i++)
    {
        printf("%.2X ", bytes[i]);
    }
    printf("\n");
}

int main(void)
{
    setlocale(LC_ALL, "RUS");

    
    printf("=== ЗАДАНИЕ 3 (смещение указателей) ===\n");

    double d = 1.5, *pd = &d;
    printf("double:       addr = %p, *pd = %g\n", (void *)pd, *pd);
    pd++;
    printf("  после pd++: addr = %p (смещение на %zu байт)\n", (void *)pd, sizeof(double));
    pd--;

    char ch = 'A', *pc = &ch;
    printf("char:         addr = %p, *pc = %c\n", (void *)pc, *pc);
    pc++;
    printf("  после pc++: addr = %p (смещение на %zu байт)\n", (void *)pc, sizeof(char));
    pc--;

    long double ld = 3.14, *pld = &ld;
    printf("long double:  addr = %p, *pld = %Lg\n", (void *)pld, *pld);
    pld++;
    printf("  после pld++: addr = %p (смещение на %zu байт)\n", (void *)pld, sizeof(long double));
    pld--;

    short sh = 10, *psh = &sh;
    printf("short:        addr = %p, *psh = %d\n", (void *)psh, *psh);
    psh++;
    printf("  после psh++: addr = %p (смещение на %zu байт)\n", (void *)psh, sizeof(short));
    psh--;

    unsigned int ui = 42, *pui = &ui;
    printf("unsigned int: addr = %p, *pui = %u\n", (void *)pui, *pui);
    pui++;
    printf("  после pui++: addr = %p (смещение на %zu байт)\n", (void *)pui, sizeof(unsigned int));
    pui--;

    _Bool b = 1, *pb = &b;
    printf("_Bool:        addr = %p, *pb = %d\n", (void *)pb, *pb);
    pb++;
    printf("  после pb++: addr = %p (смещение на %zu байт)\n\n", (void *)pb, sizeof(_Bool));
    pb--;

    printf("=== ЗАДАНИЕ 4 (перемещение по массиву с указателем) ===\n");
    float array[10] = { 1.1f, 2.2f, 3.3f, 4.4f, 5.5f, 6.6f, 7.7f, 8.8f, 9.9f, 10.0f };
    float *ptr_a;

  
    printf("4.1 array    = %p\n", (void *)array);
    printf("    &array[0] = %p\n", (void *)&array[0]);
    printf("    &array    = %p\n\n", (void *)&array);

    ptr_a = array;
    printf("4.2 Начало:  ptr_a = %p, *ptr_a = %.1f\n", (void *)ptr_a, *ptr_a);
    ptr_a++;
    printf("    ptr_a++: ptr_a = %p, *ptr_a = %.1f\n", (void *)ptr_a, *ptr_a);
    ptr_a = ptr_a + 4;
    printf("    ptr_a+4: ptr_a = %p, *ptr_a = %.1f\n", (void *)ptr_a, *ptr_a);
    ptr_a = ptr_a - 2;
    printf("    ptr_a-2: ptr_a = %p, *ptr_a = %.1f\n\n", (void *)ptr_a, *ptr_a);


    printf("4.3 Прямой проход (шаг 2):\n");
    for (ptr_a = array; ptr_a < array + 10; ptr_a += 2)
    {
        printf("    %p -> %.1f\n", (void *)ptr_a, *ptr_a);
    }

  
    printf("\n4.4 Обратный проход (декремент):\n");
    for (ptr_a = array + 9; ptr_a >= array; ptr_a--)
    {
        printf("    %p -> %.1f\n", (void *)ptr_a, *ptr_a);
    }

    printf("\n=== ЗАДАНИЕ 5 (побайтовый вывод числа) ===\n");
    int x = 0x12345678;
    int *prt = &x;
    unsigned char *a = (unsigned char *)prt;
    unsigned char *a1 = a + 3;
    unsigned char *a2 = a + 2;
    unsigned char *a3 = a + 1;
    unsigned char *a4 = a;

    printf("Байты от старшего адреса к младшему:\n");
    printf("%.2x\n%.2x\n%.2x\n%.2x\n", *a1, *a2, *a3, *a4);

    if (*a == 0x78)
        printf("Вывод: порядок байтов в системе — little-endian (прямое размещение от младшего байта).\n\n");
    else
        printf("Вывод: порядок байтов в системе — big-endian (обратное размещение).\n\n");

    int i_val = 12345;
    float f_val = 12345.0f;
    double d_val = 12345.0;

    print_bytes(&i_val, sizeof(i_val), "int    12345  ");
    print_bytes(&f_val, sizeof(f_val), "float  12345.0");
    print_bytes(&d_val, sizeof(d_val), "double 12345.0");

    return 0;
}