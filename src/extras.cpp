#include "extras.hpp"

//Variables
    float drivetrainSpeedConstant = 0.85;
    float currentDriveSpeedMultiplier = 1.0;

/*
Motor velocity conversion
mostly for my own simplification
*/
	double motorVelocity(double givenVelocity) {
	    return (std::max(std::min(((givenVelocity * 127.0) / 100.0), 127.0), -127.0));
	}

/*
Slowed driving while holding a button
ideal for better control when desired
*can be turned off in main.cpp
(where joystick positions are taken)*
*/
	float drivetrainSpeedModifier(const std::optional<pros::controller_digital_e_t>& button, const bool& invertedSpeed) {
        if (invertedSpeed) {
            if (buttonStatus(button)) {
			currentDriveSpeedMultiplier = 1;
			return 1;
		    }

            currentDriveSpeedMultiplier = drivetrainSpeedConstant;
            return drivetrainSpeedConstant;
        }

		if (buttonStatus(button)) {
			currentDriveSpeedMultiplier = drivetrainSpeedConstant;
			return drivetrainSpeedConstant;
		}

		currentDriveSpeedMultiplier = 1;
		return 1;
	}

/*
Checks if a button is pressed or even exists
then asks which type of button press we want
*/
    bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum ButtonPressTypes& pressType) {
        if (button) {
            if (pressType == ButtonPressTypes::NEW_PRESS) {
                return master.get_digital_new_press(*button);
            }

            if (pressType == ButtonPressTypes::NEW_RELEASE) {
                return master.get_digital_new_release(*button);
            }

            return master.get_digital(*button);
        }

        return false;
    }
    
//PID exit condition
    bool exitConditionPID(const double desiredPosition, const int time, const motorPIDSensor sensor, const motorPIDConditions exitConditions) {
        if (!exitConditions.isAnyExitCondition) {
            return true;
        }

        if (exitConditions.timeoutExitCondition && *exitConditions.timeoutExitCondition <= time) {
            return false;
        }

        for (const buttonInput& button : exitConditions.buttonsExitCondition) {
            if (buttonStatus(button.button, button.pressType)) {
                return false;
            }
        }

        if (exitConditions.errorExitCondition) {
            double currentPosition = 0;
            if (sensor.rotationSensor) {
                currentPosition = sensor.rotationSensor->get_position()/100.0;
            } else {
                currentPosition = sensor.motorSensor->get_position();
            }
            if (*exitConditions.errorExitCondition > std::abs(currentPosition - desiredPosition)) {
                return false;
            }
        }

        return true;
    }

//P value updates
    double returnP(const double desiredPosition, const double currentPosition) {
        return desiredPosition - currentPosition;
    }

//I value updates
    double returnI(const double previousI, const double previousPosition, const double currentPosition, const double desiredPosition) {
        bool crossedTarget;
        if (std::signbit(previousPosition - desiredPosition) == std::signbit(currentPosition - desiredPosition)) {
            crossedTarget = false;
        } else {
            crossedTarget = true;
        }

        if (crossedTarget) {
            return 0;
        }

        return previousI + (0.025 * (desiredPosition - currentPosition));
    }

//D value updates
    double returnD(const double currentPosition, const double previousPosition) {
        return (previousPosition - currentPosition)/0.025;
    }

/*
THIS FUNCTION THREADS
Do not call it for a singular motor multiple times unless certain
that the old task has ended by the new call
*/
    void motorPID(pros::Motor& motor, const double desiredPosition, motorPIDSensor sensor, const struct motorPIDValues PID, const struct motorPIDConditions exitConditions) {
        //Defaults sensor to given motor if no sensor given
            if (!sensor.rotationSensor && !sensor.motorSensor) {
                sensor.motorSensor = &motor;
            }
        
        //Declares PID and gives starting values
            double previousPosition;
            double currentPosition;
            if (sensor.rotationSensor) {
                currentPosition = (sensor.rotationSensor->get_position()/100.0);
            } else {
                currentPosition = sensor.motorSensor->get_position();
            }
            previousPosition = currentPosition;
            double P = 0;
            double I = 0;
            double D = 0;
            int time = 0;
            double velocity = 0;
    
        //Runs PID program
            while (exitConditionPID(desiredPosition, time, sensor, exitConditions)) {
                //Runs PID calculations
                    if (sensor.rotationSensor) {
                        currentPosition = sensor.rotationSensor->get_position()/100.0;
                    } else {
                        currentPosition = sensor.motorSensor->get_position();
                    }
                    P = returnP(desiredPosition, currentPosition);
                    I = returnI(I, previousPosition, currentPosition, desiredPosition);
                    D = returnD(currentPosition, previousPosition);
                    previousPosition = currentPosition;
                
                //Uses PID on motor and gives small delay
                    velocity = std::clamp((P * PID.kP) + (I * PID.kI) + (D * PID.kD), -PID.maxSpeed, PID.maxSpeed);
                    if (0 < velocity && velocity < PID.minSpeed) {
                        velocity = PID.minSpeed;
                    }
                    if (-PID.minSpeed < velocity && velocity < 0) {
                        velocity = -PID.minSpeed;
                    }
                    motor.move(velocity);
                    pros::delay(25);
                    time += 25;
            }
            motor.brake();
    }

/*
Clears lcd lines between given domain
*/
    void clearlcdLines (int start, int end) {
            for (int i = std::max(start,0); i <= std::min(end,7); i++) {
                pros::lcd::clear_line(i);
            }
    }