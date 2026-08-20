#include <stdio.h>
#include <stdint.h>

void soma(int a, int b);

int main(void)
{

    int data[2] = {5, 7};
    int a = 10;
    int b = 10;

    printf("XOR = %d\n", (a^b));

    return 0;
}

void soma(int a, int b)
{
    int x = a;
    int y = b;

    int res = x + b;

    printf("resultado: %d\n", res);
}