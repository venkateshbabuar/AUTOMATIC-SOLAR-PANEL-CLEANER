#include <LPC21xx.h>

#define LDR   (1<<8)    // P0.8
#define IR    (1<<9)    // P0.9
#define FWD   (1<<4)    // P0.4
#define REV   (1<<5)    // P0.5

void delay(unsigned int d)
{
    unsigned int i;
    for(i=0;i<d;i++);
}

int main()
{
    IO0DIR |= FWD | REV;      // Motor pins output
    IO0DIR &= ~(LDR | IR);    // Sensor pins input

    while(1)
    {
        if(IO0PIN & LDR)      // Day time
        {
            if(!(IO0PIN & IR)) // Object detected
            {
                IO0SET = FWD;
                IO0CLR = REV;
                delay(3000000);

                IO0SET = REV;
                IO0CLR = FWD;
                delay(3000000);

                IO0CLR = FWD | REV;
            }

            delay(18000000);   // ~30 min delay (approx)

            IO0SET = FWD;
            IO0CLR = REV;
            delay(3000000);

            IO0SET = REV;
            IO0CLR = FWD;
            delay(3000000);

            IO0CLR = FWD | REV;
        }
        else
        {
            IO0CLR = FWD | REV;   // Night → motor OFF
        }
    }
}
