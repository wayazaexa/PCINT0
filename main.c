#include <avr/io.h>
#include <avr/interrupt.h>

#define LED_PIN PD1

int main(void) {
    DDRD |= _BV(LED_PIN); // Sätt PD1 till output
    DDRB &= ~_BV(PB0); // Sätt PB0 (PCINT0 pinnen) till input

    // Vi ska trigga på en förändring på någon av pinnarna i PORTB, vilket betyder att vi vill sätta PCIE0 till 1
    //    i PCICR-registret (enligt sida 56).
    PCICR |= _BV(PCIE0);

    // Nästa steg för att slå igång PCINT0 är att sätta rätt bit i PCMSK0 (enligt sida 57)
    PCMSK0 |= _BV(PCINT0);

    sei(); // Tredje steget: Slå igång interrupts globalt

    while(1) {} // Tom loop
}

// PCINT0 = PORTB
ISR(PCINT0_vect) {
    const uint8_t pinMask = _BV(PCINT0); // Vi sätter en bitmask till att vara 1 där PCINT0 ligger
    static uint8_t prevState = 0; // Spara förra statet => statisk variabel så att den sparas mellan anrop
    uint8_t currState = PINB; // Läs av PINB-registret för att se vilka insignaler på PORTB som är höga
    uint8_t changedPins = currState ^ prevState; // XOR plockar fram vilka pins som har förändrats sen sist
    prevState = currState; // Spara undan nuvarande state till nästa gång

    if (changedPins & pinMask) { // Om pinnen vi är ute efter har förändrats
        if (currState & pinMask) { // Om pin D0 är HÖG
            PORTD &= ~_BV(LED_PIN); // Sätt LED-pinnen till LÅG
        }
        else { // Pin D0 är låg
            PORTD |= _BV(LED_PIN); // Sätt LED-pinnen till HÖG
        }
    }
}
