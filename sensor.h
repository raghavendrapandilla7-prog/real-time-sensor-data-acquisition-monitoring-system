#ifndef SENSOR_H
#define SENSOR_H

#define AVERAGE_SIZE 8

#define TEMP_LIMIT  450     /* 45.0 C, in tenths of a degree */
#define LIGHT_LIMIT 20      /* percent */

/* Keeps the last 8 ADC readings. Must start as all zeros. */
struct average {
    unsigned int values[AVERAGE_SIZE];
    unsigned int sum;
    unsigned int count;
    unsigned int next;
};

unsigned int average_add(struct average *a, unsigned int value);
unsigned int adc_to_temperature(unsigned int adc);
unsigned int adc_to_light(unsigned int adc);
int is_alarm(unsigned int temperature, unsigned int light);

#endif
