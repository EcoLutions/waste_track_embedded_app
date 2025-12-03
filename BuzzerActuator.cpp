#include "BuzzerActuator.h"
#include <Arduino.h>

const Command BuzzerActuator::ON_ALERT_COMMAND = Command(ON_ALERT_COMMAND_ID);
const Command BuzzerActuator::OFF_ALERT_COMMAND = Command(OFF_ALERT_COMMAND_ID);

BuzzerActuator::BuzzerActuator(int pin, bool initialState, CommandHandler* commandHandler)
    : Actuator(pin, commandHandler), state(initialState) {
    
}

void BuzzerActuator::handle(Command command) {
    if (command == OFF_ALERT_COMMAND) {
        setState(false);
    } else if (command == ON_ALERT_COMMAND) {
        setState(true);
    }
    Actuator::handle(command); // Propagate to handler if set
}

bool BuzzerActuator::getState() const {
    return state;
}

void BuzzerActuator::setState(bool newState) {
    state = newState;
    if (newState) {
      tone(pin, 300);
    }
    else {
      noTone(pin);
    }
  
}