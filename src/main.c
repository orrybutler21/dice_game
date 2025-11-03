#include <Arduino.h>
#include <avr/io.h>
#include <avr/delay.h>
#include <avr/interrupt.h>
#include <stdlib.h>

uint32_t ms_counter = 0;

void init_interupts() {
    TCCR0A |= (1 << WGM01);
    TCCR0A &= ~(1 << WGM00);
    TCCR0A &= ~(1 << WGM02);

    TCCR0B &= ~(1 << CS02);
    TCCR0B |= (1 << CS01);
    TCCR0B |= (1 << CS00);

    OCR0A = 249;

    TIMSK0 |= (1<<OCIE0A);

    sei();
}

ISR(TIMER0_COMPA_vect) {
    ms_counter++;
}

uint32_t sysTime(void) {
    uint32_t time;
    cli();
    time = ms_counter;
    sei();
    return time;
}

void reset_pins() {
    PORTD &= ~(1 << PD1);
    PORTD &= ~(1 << PD2);
    PORTD &= ~(1 << PD3);
    PORTD &= ~(1 << PD4);
    PORTD &= ~(1 << PD5);
    PORTD &= ~(1 << PD6);
}

void set_pins_random(int number) {
    for (int i = 1; i <= number; i++) {
        PORTD |= (1 << i);
    }
}

int main() {
    DDRD = (1 << DDD2) | (1 << DDD1) | (1 << DDD3) | (1 << DDD4) | (1 << DDD5) | (1 << DDD6);

    DDRB &= ~(1 << DDB3);

    init_interupts();

    uint32_t current_time;
    uint32_t debounce_delay = 50;
    uint32_t current_state;
    uint32_t read_state;
    uint32_t last_state = 0;
    int random_number;

    while(1) {
        read_state = (PINB & (1 << PB3));
        read_state = (PINB & (1 << PINB3));
        if(read_state != last_state) {
            current_time = sysTime();
        }
        
        if ((sysTime() - current_time) > debounce_delay) {
            if (read_state != current_state) {
                current_state = read_state;
                if (current_state == (1 << PINB3)) {
                    reset_pins();
                    random_number = (rand() % 6) + 1;
                    set_pins_random(random_number);
                }
            }
        }
        last_state = read_state;
    }
}