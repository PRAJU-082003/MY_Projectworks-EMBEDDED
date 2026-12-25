
#include <reg51.h>

sbit RS = P2^0;
sbit EN = P2^1;
sbit BUZZER = P2^2;

unsigned char msg[32];
unsigned char i = 0;

void delay(unsigned int t)
{
    unsigned int a,b;
    for(a=0; a<t; a++)
        for(b=0; b<120; b++);
}

void lcd_cmd(unsigned char cmd)
{
    P1 = cmd;
    RS = 0;
    EN = 1;
    delay(2);
    EN = 0;
}

void lcd_data(unsigned char dat)
{
    P1 = dat;
    RS = 1;
    EN = 1;
    delay(2);
    EN = 0;
}

void lcd_init()
{
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x06);
    lcd_cmd(0x01);
    delay(5);
}

void lcd_string(unsigned char *s)
{
    while(*s)
        lcd_data(*s++);
}

void uart_init()
{
    TMOD = 0x20;
    TH1 = 0xFD;
    SCON = 0x50;
    TR1 = 1;
}

unsigned char uart_receive()
{
    while(RI == 0);
    RI = 0;
    return SBUF;
}

void main()
{
    unsigned char ch;

    BUZZER = 1;
    lcd_init();
    uart_init();

    lcd_cmd(0x80);
    lcd_string("Bluetooth Notice");
    lcd_cmd(0xC0);
    lcd_string("Board Ready");

    delay(1000);

    while(1)
    {
        i = 0;

        while(1)
        {
            ch = uart_receive();

            if(ch == '\n' || ch == '\r')
                break;

            if(i < 31)
                msg[i++] = ch;
        }

        msg[i] = '\0';

        lcd_cmd(0x01);
        lcd_cmd(0x80);
        lcd_string(msg);

        BUZZER = 0;
        delay(100);
        BUZZER = 1;
    }
}
