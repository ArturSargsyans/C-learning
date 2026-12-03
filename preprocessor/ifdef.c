#include <stdio.h>

#define LIMIT 5

int main(void)
{

    int i;
    for(i=0;i<LIMIT;i++)
        puts("ok");
    #ifndef CHECK
        #define CHECK "OG"
        puts(CHECK);
    #endif

    return 0;

}