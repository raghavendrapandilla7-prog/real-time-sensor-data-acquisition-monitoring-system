/* Sensor calculations. No hardware access, so this file can be tested on a PC. */
#include "sensor.h"

#define ADC_MAX  1023       /* 10-bit ADC */
#define VREF_MV  3300       /* 3.3 V reference */

/* Adds a reading and returns the average of the latest readings. */
unsigned int average_add(struct average *a, unsigned int value)
{
    a->sum -= a->values[a->next];       /* remove the oldest reading */
    a->sum += value;
    a->values[a->next] = value;
    a->next = (a->next + 1) % AVERAGE_SIZE;
    if (a->count < AVERAGE_SIZE)
        a->count++;
    return a->sum / a->count;
}

/* LM35 gives 10 mV per degree, so 1 mV is 0.1 C. Returns tenths of a degree. */
unsigned int adc_to_temperature(unsigned int adc)
{
    return adc * VREF_MV / ADC_MAX;
}

/* Returns 0 to 100 percent. */
unsigned int adc_to_light(unsigned int adc)
{
    return adc * 100 / ADC_MAX;
}

/* Alarm when it is too hot or too dark. */
int is_alarm(unsigned int temperature, unsigned int light)
{
    return temperature >= TEMP_LIMIT || light <= LIGHT_LIMIT;
}
