#include <stdio.h>
#include <stdbool.h>
#include <limits.h>
#include <stdlib.h>

#define BUFFER_CLEAR while (getchar() != '\n') {continue;}

#define POWER_MASK 0x01
#define LED_MASK 0x02
#define BUZZER_MASK 0x04
#define SENSOR_MASK 0x08
#define MODE_MASK 0x30
#define ERROR_MASK 0x40

#define ON_BIT(X, MASK) X |= MASK
#define OFF_BIT(X,MASK) X &= ~MASK

#define CHECK_BIT(X, MASK) ((((X) & (MASK)) == (MASK)) ? "ON" : "OFF")

#define MODE_NORMAL 0
#define MODE_ECO 1
#define MODE_TURBO 2
#define MODE_SLEEP 3

unsigned char reg = 252;
void show_bits(unsigned char reg);
void display_reg(void);
int config(void);
void toggle(unsigned char mask);
void set_mode(void);
void show_mode(void);

int main(void)
{
    puts("\t############# DEVICE CONTROL REGISTER ############");
    
    int choice;
    while(1)
    {
        puts("\n\t\tOptions\n\t\t1.Display current state\n\t\t2.Configure\n\t\t3.Set Mode\n (PRESS 0 To EXIT)");
        if(scanf("%d", &choice))
        {

                switch(choice)
                {
                    case 1:
                        display_reg();
                        break;
                    case 2:
                        config();
                        break;
                    case 3:
                        show_mode();
                        set_mode();
                        break;
                    case 0:
                        exit(EXIT_SUCCESS);
                    default:
                        puts("invalid input");
                        break;
                }       
        }
        else
        {
            BUFFER_CLEAR;
            puts("Invalid input, try again");
        }
    }
    
    return 0;
            
}

void set_mode(void)
{
    puts("Choose the mode to set (enter corresponding int)\n1.Normal\n2.Eco3\n3.Turbo\n4.Sleep");
    
    int choice;
    while(1)
    {
        if(scanf("%d", &choice) != 1)
        {
            BUFFER_CLEAR;
            puts("invalid input");
        }
        else if(choice>0 && choice<=4)
        {
            switch(choice)
            {
                case 1:
                    reg &= ~MODE_MASK;
                    show_mode();
                    break;
                case 2:
                    reg &= ~MODE_MASK;
                    reg |= (MODE_ECO<<4);
                    show_mode();
                    break;
                case 3:
                    reg &= ~MODE_MASK;
                    reg |= (MODE_TURBO<<4);
                    show_mode();
                    break;
                case 4:
                    reg &= ~MODE_MASK;
                    reg |= (MODE_SLEEP<<4);
                    show_mode();
                    break;
                default: 
                    puts("unknown mode");
            }
        break;
        }
        else if(choice == 0)
            break;
        else
            puts("Invalid input");
    }

}

void show_mode(void)
{
    printf("\n\nOperating in ");
    switch(((reg & MODE_MASK)>>4))
    {
        case MODE_ECO: puts("Eco Mode"); break;
        case MODE_NORMAL: puts("Normal Mode"); break;
        case MODE_SLEEP: puts("Sleep Mode"); break;
        case MODE_TURBO: puts("Turbo mode"); break;
        default: puts("unknown mode"); break;
    }
}

void toggle(unsigned char mask)
{
    int k;
    while(1)
    {
        printf("Currently %s\n press 1 to toggle, 0 to exit", CHECK_BIT(reg, mask));
        if(scanf("%d", &k) == 1){
            if(k == 0)
                break;
            else if(k == 1)
            {
                reg^=mask;
                printf("turned %s\n", CHECK_BIT(reg, mask));
                break;
            }
            else
            {
                puts("invalid input");
            }
        }
        else
        {
            puts("Invalid input");
            BUFFER_CLEAR;
        }
    }
}

int config(void)
{
    int choice;

    puts("Choose among following configurations\n1.POWER\n2.LED\n3.BUZZER\n4.SENSOR\n5.ERROR\npress 0 to return to main menu");
    if(scanf("%d", &choice))
    {
        switch(choice)
        {
            case 1:
                toggle(POWER_MASK);
                break;
            case 2:
                toggle(LED_MASK);
                break;
            case 3:
                toggle(BUZZER_MASK);
                break;
            case 4:
                toggle(SENSOR_MASK);
                break;
            case 5:
                toggle(ERROR_MASK);
                break;
            case 0:
                return 0;
            default:
                puts("no such configuration");
        }
    }
    else
    {
        BUFFER_CLEAR;
        puts("Invalid input");
        return 0;
    }
    return 1;
    
}

void display_reg(void)
{
    printf("The register value in hexadecimal is 0x%02x\n", reg);

    puts("In Binary");
    show_bits(reg);

    puts("Device states");
    if((reg & POWER_MASK) == POWER_MASK)
        puts("Power ON");
    else
        puts("Power OFF");
    if((reg & LED_MASK) == LED_MASK)
        puts("LED ON");
    else
        puts("LED OFF");
    if((reg & BUZZER_MASK) == BUZZER_MASK)
        puts("Buzzer ON");
    else
        puts("Buzzer OFF");
    if((reg & SENSOR_MASK) == SENSOR_MASK)
        puts("Sensor ON");
    else 
        puts("Sensor OFF");
    if((reg & ERROR_MASK) == ERROR_MASK)
        puts("Error state");
    else
        puts("No errors");

    show_mode();

}


void show_bits(unsigned char reg)
{
    int i;
    
    const static int size = CHAR_BIT * sizeof(unsigned char);
    char ps[size+1];

    for(i = size-1; i>=0; i--, reg>>=1)
    {
        ps[i] = (1 & reg) + '0';   
    }

    ps[size] = '\0';

    for(i = 0; i<size; i++)
    {
        if(i % 4 == 0)
            putchar(' ');
        printf("%c", ps[i]);
    }
    putchar('\n');
}



