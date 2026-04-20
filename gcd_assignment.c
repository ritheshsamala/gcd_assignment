#include <stdio.h>
#include "pico/stdlib.h"

#define LED1 26
#define LED2 27
#define LED3 28
#define LED4 29

int gcd(int a, int b) {
    while (a != b) {
        if (a > b) {
            a = a - b;
        } else {
            b = b - a;
        }
    }
    return a;
}

void init_leds(void) {
    gpio_init(LED1);
    gpio_set_dir(LED1, GPIO_OUT);

    gpio_init(LED2);
    gpio_set_dir(LED2, GPIO_OUT);

    gpio_init(LED3);
    gpio_set_dir(LED3, GPIO_OUT);

    gpio_init(LED4);
    gpio_set_dir(LED4, GPIO_OUT);
}

void display_binary_on_leds(int value) {
    gpio_put(LED1, value & 1);
    gpio_put(LED2, (value >> 1) & 1);
    gpio_put(LED3, (value >> 2) & 1);
    gpio_put(LED4, (value >> 3) & 1);
}

int main() {
    stdio_init_all();
    init_leds();

    sleep_ms(2000);

    while (1) {
        int a, b, result;

        // Output 1: from your S#
        a = 73;
        b = 70;
        result = gcd(a, b);
        printf("Variable 1: %d\r\n", a);
        printf("Variable 2: %d\r\n", b);
        printf("The GCD of the two values is: %d\r\n\r\n", result);

        if (result <= 15) {
            display_binary_on_leds(result);
            sleep_ms(3000);
            display_binary_on_leds(0);
        }

        // Output 2: relatively prime
        a = 13;
        b = 2;
        result = gcd(a, b);
        printf("Variable 1: %d\r\n", a);
        printf("Variable 2: %d\r\n", b);
        printf("The GCD of the two values is: %d\r\n\r\n", result);

        // Output 3: not relatively prime
        a = 36;
        b = 24;
        result = gcd(a, b);
        printf("Variable 1: %d\r\n", a);
        printf("Variable 2: %d\r\n", b);
        printf("The GCD of the two values is: %d\r\n\r\n", result);

        printf("--------------------------------\r\n");
        sleep_ms(5000);
    }

    return 0;
}