#ifndef BUZZER_ACTUATOR_H
#define BUZZER_ACTUATOR_H

#include "Actuator.h"

class BuzzerActuator : public Actuator {
private:
    bool state;
public:
    static const int ON_ALERT_COMMAND_ID = 0; ///< Unique ID for turn-on command.
    static const int OFF_ALERT_COMMAND_ID = 1; ///< Unique ID for turn-off command.
    static const Command ON_ALERT_COMMAND; ///< Predefined command to turn the buzzer ON.
    static const Command OFF_ALERT_COMMAND; ///< Predefined command to turn the buzzer OFF.

    BuzzerActuator(int pin, bool initialState = false, CommandHandler* commandHandler = nullptr);

    void handle(Command command) override;
    bool getState() const;
    void setState(bool newState);
};

#endif 