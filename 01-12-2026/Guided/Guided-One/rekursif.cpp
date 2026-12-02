#include "rekursif.h"

int pangkat_2(int x)
{
    if (x == 0)
    {
        return 1; // Basis: 2^0 = 1
    }
    else
    {
        return 2 * pangkat_2(x - 1); // Rekurens: 2^x = 2 * 2^(x-1)
    }
}