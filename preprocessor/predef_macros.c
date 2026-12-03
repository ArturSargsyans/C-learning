#include <stdio.h>
#define SIZE


#define MYTYPE(X) _Generic((X),\
int: "int", \
float: "float",\
double: "double",\
default: "other")

void functionik(void);

int main(void)
{
    // printf("%s\n", __DATE__);
    // printf("%s\n", __FILE__);
    // puts(__TIME__);
    // functionik();
    // printf("%d\n", __LINE__);
    // printf("%ld\n", __STDC_VERSION__);
    // #if __STDC_VERSION__ == 201112L
    // #error Not C11
    // #endif

    float x = 20.8;
    printf("%d\n",_Generic(, int: 0, float: 1.5));
    printf("%s\n", MYTYPE(x));

    return 0;
    
}

void functionik(void)
{
    printf("This code is from function %s\n", __func__);
}
