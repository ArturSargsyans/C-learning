#include <stdio.h>
#include <limits.h>
#include <stdbool.h>

// BIT FIELD
#define SOLID 0
#define DOTTED 1
#define DASHED 2
#define BLUE 4
#define GREEN 2
#define RED 1
#define BLACK 0
#define YELLOW (RED | GREEN)
#define MAGENTA (RED | BLUE)
#define CYAN (GREEN | BLUE)
#define WHITE (RED | GREEN | BLUE)


//BITWISE CONSTANTS
#define OPAQUE 0x1
#define FILL_BLUE 0x8
#define FILL_GREEN 0x4
#define FILL_RED 0x2
#define FILL_MASK 0xE
#define BORDER 0x100
#define BORDER_BLUE 0x800
#define BORDER_GREEN 0x400
#define BORDER_RED 0x200
#define BORDER_MASK 0xE00
#define B_SOLID 0
#define B_DOTTED 0x1000
#define B_DASHED 0x2000
#define STYLE_MASK 0x3000

#define B_SOLID 0
#define B_DOTTED 0x1000
#define B_DASHED 0x2000

struct box_props {
    bool opaque                 : 1;
    unsigned int fill_color     : 3;
    unsigned int                : 4;
    bool show_border            : 1;
    unsigned int border_color   : 3;
    unsigned int border_style   : 2;
    unsigned int                : 2;
};

union Views {
    struct box_props st_view;
    unsigned short us_view;
};


void show_settings(const struct box_props *pb);
void show_settings1(unsigned short);
char * itobs(int n, char *ps);
void show_bstr(const char * str);


const char * colors[8] = {"black", "red", "green", "yellow", "blue", "magenta", "cyan", "white"};

int main(void)
{
    union Views box = {{true, CYAN, true, GREEN, DOTTED}};
    printf("Box settings using struct\n");
    show_settings(&box.st_view);
    printf("\nBox settings using unsigned int\n");
    show_settings1(box.us_view);


    char bin_str[8 * sizeof(unsigned int) + 1];

    printf("\n\nHere are the bits for unsigned short int\n");
    itobs(box.us_view, bin_str);
    show_bstr(bin_str);
    

    box.us_view &= ~FILL_MASK;
    box.us_view ^= OPAQUE;
    box.us_view &= ~BORDER_MASK;
    box.us_view |= BORDER_GREEN;
    box.us_view &= ~STYLE_MASK;
    box.us_view |= B_SOLID;

    printf("\nModified settings\n");
    show_settings1(box.us_view);
    
    printf("\n\nHere are the bits for unsigned short int\n");

    itobs(box.us_view, bin_str);
    show_bstr(bin_str);
    return 0;
}


void show_settings(const struct box_props *pb)
{
    printf("\nBox is %s", pb->opaque == true ? "opaque" : "transparent");
    printf("\nBox fill color is %s", colors[pb->fill_color]);
    printf("\nBorder is %s", pb->show_border == true ? "shown" : "not shown");
    printf("\nBorder color is %s", colors[pb->border_color]);
    printf("\nBorder is ");
    switch(pb->border_style){
        case SOLID:
            printf("solid.\n"); break;
        case DOTTED:
            printf("dotted.\n"); break;
        case DASHED:
            printf("dashed.\n"); break;
        default:
            printf("unknown style\n"); break;
    }
}

void show_settings1(unsigned short us)
{
    printf("\nFill is %s", (us & OPAQUE) == OPAQUE ? "opaque" : "transparent");
    printf("\nFill color is %s", colors[(us>>1)&07]);
    printf("\nBorder is %s", (us & BORDER) == BORDER ? "shown" : "not shown");
    printf("\nBorder color is %s", colors[(us>>9)&07]);
    printf("\nBorder style is ");
    switch(us & STYLE_MASK){
        case B_SOLID: printf("solid\n"); break;
        case B_DOTTED: printf("dotted\n"); break;
        case B_DASHED: printf("dashed\n"); break;
        default: printf("unknown type\n"); break;
    }

}


char * itobs(int num, char * ps)
{
    int i;
    const static int size = CHAR_BIT * sizeof(int);

    for(i = size -1; i>=0; i--, num>>=1)
    {
        ps[i] = (01 & num) + '0';   
    }
    ps[size] = '\0';
    return ps;
}

void show_bstr(const char * str)
{
    int i=0;

    while(str[i])
    {
        putchar(str[i]);

        if(++i % 4 == 0 && str[i])
            putchar(' ');
    }

    putchar('\n');
}