#include <stdio.h>
#include <iostream>
using namespace std;

void print_8_colours()
{
    for (int i = 0; i < 108; i++)
    {
        if (i % 9 == 0 && i != 0)
            cout << endl;
        printf("\033[%dm %3d\033[m", i, i);
    }
}

int frajer() {
    print_8_colours();
}
