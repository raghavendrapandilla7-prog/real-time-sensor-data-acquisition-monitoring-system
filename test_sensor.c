/* Tests for sensor.c. Runs on a PC. */
#include <stdio.h>
#include "sensor.h"

static int failed;

static void check(const char *name, unsigned int actual, unsigned int expected)
{
    if (actual == expected) {
        printf("PASS: %s\n", name);
    } else {
        printf("FAIL: %s: expected %u, got %u\n", name, expected, actual);
        failed = 1;
    }
}

int main(void)
{
    struct average a = {0};
    int i;

    check("first reading", average_add(&a, 100), 100);
    check("average of two", average_add(&a, 200), 150);
    for (i = 0; i < AVERAGE_SIZE; i++)
        average_add(&a, 1023);
    check("old readings are dropped", average_add(&a, 1023), 1023);

    check("temperature at 0 V", adc_to_temperature(0), 0);
    check("temperature at 250 mV", adc_to_temperature(78), 251);
    check("temperature at 3.3 V", adc_to_temperature(1023), 3300);
    check("light minimum", adc_to_light(0), 0);
    check("light maximum", adc_to_light(1023), 100);

    check("normal", is_alarm(449, 21), 0);
    check("too hot", is_alarm(450, 21), 1);
    check("too dark", is_alarm(449, 20), 1);

    return failed;
}
