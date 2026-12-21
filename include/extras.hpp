#include "globals.hpp"
#include "pros/misc.h"
#include "pros/misc.hpp"

//Variables
    extern float drivetrainSpeedConstant;
    extern float currentDriveSpeedMultiplier;
//Enums for classes
    enum class ButtonPressTypes {
        HELD,
        NEW_PRESS,
        NEW_RELEASE
    };
//Structs
    struct motorPIDValues {
        double kP = 1;
        double kI = 0;
        double kD = 0.1;
        double maxSpeed = 127.0;
        double minSpeed = 0.0;
    };
    
    struct buttonInput {
        pros::controller_digital_e_t button;
        ButtonPressTypes pressType = ButtonPressTypes::HELD;
    };

    struct motorPIDConditions {
        bool isAnyExitCondition = true;
        std::optional<double> errorExitCondition = 5;
        std::optional<int> timeoutExitCondition = 10000;
        std::vector<buttonInput> buttonsExitCondition = {};
    };

    struct motorPIDSensor {
        pros::Rotation *rotationSensor = nullptr;
        pros::Motor *motorSensor = nullptr;
    };
//Functions
    double motorVelocity(double givenVelocity);
    void clearlcdLines (int start = 0, int end = 7);
    float drivetrainSpeedModifier(const std::optional<pros::controller_digital_e_t>& button = std::nullopt, const bool& invertedSpeed = false);
    bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const ButtonPressTypes& pressType = ButtonPressTypes::HELD);
    bool exitConditionPID(const double desiredPosition, const int time, const motorPIDSensor sensor, const motorPIDConditions exitConditions);
    double returnP(const double desiredPosition, const double currentPosition);
    double returnI(const double previousI, const double previousPosition, const double currentPosition, const double desiredPosition);
    double returnD(const double currentPosition, const double previousPosition);
    void motorPID(pros::Motor& motor, const double desiredPosition, motorPIDSensor sensor = {}, const struct motorPIDValues PID = {}, const struct motorPIDConditions exitConditions = {});