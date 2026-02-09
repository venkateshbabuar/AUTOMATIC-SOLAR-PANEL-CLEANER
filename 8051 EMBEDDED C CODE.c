#include <reg51.h>

sbit LDR = P1^0;
sbit IR  = P1^1;
sbit MF  = P2^0;
sbit MR  = P2^1;

void delay_ms(unsigned int ms)
{
    unsigned int i,j;
    for(i=0;i<ms;i++)
        for(j=0;j<1275;j++);
}

void motor_forward()
{
    MF = 1;
    MR = 0;
}

void motor_reverse()
{
    MF = 0;
    MR = 1;
}

void motor_stop()
{
    MF = 0;
    MR = 0;
}

void main()
{
    while(1)
    {
        if(LDR == 1)  // Sunlight
        {
            if(IR == 0)  // Object detected
            {
                motor_forward();
                delay_ms(3000);
                motor_reverse();
                delay_ms(3000);
                motor_stop();
            }

            delay_ms(1800000); // 30 minutes

            motor_forward();
            delay_ms(3000);
            motor_reverse();
            delay_ms(3000);
            motor_stop();
        }
        else
        {
            motor_stop(); // Night
        }
    }
}
