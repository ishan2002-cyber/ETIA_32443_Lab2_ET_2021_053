

#define F_CPU 16000000UL  
#include <avr/io.h>
#include <util/delay.h>
#include <stdbool.h>


const uint8_t password[4] = {PD4, PD3, PD2, PD5};

uint8_t inputSequence[4];
uint8_t inputCount = 0;


bool is_button_pressed(uint8_t pinBit) {
    
    if (!(PIND & (1 << pinBit))) {
        _delay_ms(20); 
        
        
        if (!(PIND & (1 << pinBit))) {
            
            while (!(PIND & (1 << pinBit))); 
            _delay_ms(20); 
            return true;
        }
    }
    return false;
}

void verify_combination(void) {
    bool correct = true;
    
    
    for (uint8_t i = 0; i < 4; i++) {
        if (inputSequence[i] != password[i]) {
            correct = false;
            break;
        }
    }
    
    if (correct) {
        PORTB |= (1 << PB4);  
        _delay_ms(3000);      
        PORTB &= ~(1 << PB4); 
    } else {
        PORTB |= (1 << PB5);  ]
        _delay_ms(3000);      
        PORTB &= ~(1 << PB5); 
    }
    
    inputCount = 0; 
}

int main(void) {
    
    DDRB |= (1 << PB4) | (1 << PB5);
    PORTB &= ~((1 << PB4) | (1 << PB5)); 

    
    DDRD &= ~((1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5));
    
    PORTD |= (1 << PD2) | (1 << PD3) | (1 << PD4) | (1 << PD5);

    while (1) {
        
        if (is_button_pressed(PD2)) {
            inputSequence[inputCount++] = PD2;
        }
        else if (is_button_pressed(PD3)) {
            inputSequence[inputCount++] = PD3;
        }
        else if (is_button_pressed(PD4)) {
            inputSequence[inputCount++] = PD4;
        }
        else if (is_button_pressed(PD5)) {
            inputSequence[inputCount++] = PD5;
        }

        
        if (inputCount == 4) {
            verify_combination();
        }
    }
    return 0;
}