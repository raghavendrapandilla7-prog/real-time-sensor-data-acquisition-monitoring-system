/*
 * Real-time sensor data acquisition and monitoring - LPC2129
 *
 * Timer 0 interrupts every 100 ms. The main loop then reads the temperature
 * and light sensors, averages the readings and checks the limits.
 * The result is sent on UART 0 once per second.
 *
 * Keil Startup.s sets the clocks: 12 MHz crystal, 60 MHz CPU, 15 MHz peripherals.
 */
#include <LPC21xx.h>
#include "sensor.h"

#define TEMP_CHANNEL  1             /* P0.28 = AIN1 */
#define LIGHT_CHANNEL 2             /* P0.29 = AIN2 */
#define ALARM_LED     (1u << 10)    /* P0.10 */
#define SAMPLES_PER_REPORT 10       /* 10 x 100 ms = 1 second */

/* volatile: changed in the interrupt and read in main */
static volatile int sample_ready;

void timer0_isr(void) __irq
{
    sample_ready = 1;
    T0IR = 1;               /* clear the timer interrupt */
    VICVectAddr = 0;        /* tell the VIC the interrupt is finished */
}

void unused_isr(void) __irq
{
    VICVectAddr = 0;
}

static void timer_init(void)
{
    T0TCR = 2;                          /* stop and reset */
    T0PR = 15000 - 1;                   /* 15 MHz / 15000 = one count per ms */
    T0MR0 = 100 - 1;                    /* match every 100 ms */
    T0MCR = 3;                          /* interrupt and restart on match */

    VICDefVectAddr = (unsigned long)unused_isr;
    VICVectAddr0 = (unsigned long)timer0_isr;
    VICVectCntl0 = 0x20 | 4;            /* slot enabled, timer 0 is source 4 */
    VICIntEnable = 1u << 4;
    T0TCR = 1;                          /* start */
}

static void adc_init(void)
{
    PINSEL1 = (PINSEL1 & ~(0xFu << 24)) | (0x5u << 24);
}

static unsigned int adc_read(int channel)
{
    unsigned int result;

    /* channel, clock divider 4 (3.75 MHz), power on, start */
    ADCR = (1u << channel) | (3u << 8) | (1u << 21) | (1u << 24);
    do {
        result = ADDR;
    } while (!(result & (1u << 31)));   /* wait for the DONE bit */

    return (result >> 6) & 0x3FF;       /* 10-bit result */
}

static void uart_init(void)
{
    PINSEL0 = (PINSEL0 & ~0xFu) | 0x5;  /* P0.0 = TXD0, P0.1 = RXD0 */
    U0LCR = 0x83;                       /* 8 data bits, 1 stop bit, set baud rate */
    U0DLL = 98;                         /* 15 MHz / (16 x 98) = about 9600 baud */
    U0DLM = 0;
    U0LCR = 0x03;                       /* baud rate done */
    U0FCR = 0x07;                       /* enable and clear the FIFOs */
}

static void uart_char(char c)
{
    while (!(U0LSR & (1u << 5)))        /* wait until the transmitter is ready */
        ;
    U0THR = c;
}

static void uart_text(const char *text)
{
    while (*text != '\0')
        uart_char(*text++);
}

static void uart_number(unsigned int number)
{
    if (number >= 10)
        uart_number(number / 10);
    uart_char('0' + number % 10);
}

/* Example: Temp: 25.1 C, Light: 55 %, OK */
static void send_report(unsigned int temperature, unsigned int light, int alarm)
{
    uart_text("Temp: ");
    uart_number(temperature / 10);
    uart_char('.');
    uart_number(temperature % 10);
    uart_text(" C, Light: ");
    uart_number(light);
    uart_text(alarm ? " %, ALARM\r\n" : " %, OK\r\n");
}

int main(void)
{
    static struct average temp_average;
    static struct average light_average;
    int samples = 0;

    uart_init();
    adc_init();
    IODIR0 |= ALARM_LED;
    timer_init();

    while (1) {
        unsigned int temperature, light;
        int alarm;

        while (!sample_ready)
            ;
        sample_ready = 0;

        temperature = adc_to_temperature(average_add(&temp_average, adc_read(TEMP_CHANNEL)));
        light = adc_to_light(average_add(&light_average, adc_read(LIGHT_CHANNEL)));

        alarm = is_alarm(temperature, light);
        if (alarm)
            IOSET0 = ALARM_LED;
        else
            IOCLR0 = ALARM_LED;

        samples++;
        if (samples == SAMPLES_PER_REPORT) {
            samples = 0;
            send_report(temperature, light, alarm);
        }
    }
}
