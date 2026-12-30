# PC tests only. Build the firmware in Keil uVision.
test: test_sensor.c sensor.c sensor.h
	gcc -std=c99 -Wall -Wextra -Werror test_sensor.c sensor.c -o test_sensor
	./test_sensor

clean:
	rm -f test_sensor

.PHONY: test clean
