#include "main.h"
#include "helpers.hpp"
#include "autonSelector.hpp"
#include "pros/misc.h"

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	chassis.calibrate(); // calibrate the chassis. This will calibrate the IMU and reset the odometry to 0,0,0
	pros::lcd::initialize(); // initialize brain screen
	// the default rate is 50. however, if you need to change the rate, you
	// can do the following.
	// lemlib::bufferedStdout().setRate(...);
	// If you use bluetooth or a wired connection, you will want to have a rate of 10ms

	// for more information on how the formatting for the loggers
	// works, refer to the fmtlib docs

	// Auton selection
	  autonSelector({
        .moveSelectionUp = pros::E_CONTROLLER_DIGITAL_UP,
        .moveSelectionDown = pros::E_CONTROLLER_DIGITAL_DOWN,
        .backOut = pros::E_CONTROLLER_DIGITAL_B
      });

	// thread to for brain screen and position logging
	pros::Task screenTask([&]() {
		while (true) {
			// print robot location to the brain screen
			pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
			pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
			pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
			pros::lcd::print(3, "driveSpeed: %f", currentDriveSpeedMultiplier); // what speed is the drivetrain running at
			// log position telemetry
			lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
			// delay to save resources
			pros::delay(50);
		}
	});

    //Set encoder unit, brake mode, tare position, and zero position here
        Motor1.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        Motor2.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        Motor3.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        Motor4.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        Motor5.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
    
    //Set encoder unit, brake mode, tare position, and zero position here
        MotorGroup1.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        MotorGroup2.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        MotorGroup3.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        MotorGroup4.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);
        MotorGroup5.set_brake_mode(pros::E_MOTOR_BRAKE_BRAKE);

	
	//MVlib logger - straight from documentation example. See https://github.com/lewispinstein-hue/MotionView/blob/main/MVLib/README.md
	//   auto& logger = mvlib::Logger::getInstance();
	//   logger.setBuildDate(__DATE__);
	//
	//   // Attach your odom
	//   mvlib::setOdom(&chassis);
	//   // Needed for accurate speed telemetry
	//   logger.setRobot({
	//     .leftDrivetrain = &intakeLeft,
	//     .rightDrivetrain = &intakeRight
	//   });
	//
	//   logger.start();

}

/**
 * Runs while the robot is disabled
 */
void disabled() {

}

/**
 * runs after initialize if the robot is connected to field control
 */
void competition_initialize() {

}

// get a path used for pure pursuit
// this needs to be put outside a function
ASSET(example_txt); // '.' replaced with "_" to make c++ happy

/**
 * Runs during auto
 *
 * This is an example autonomous routine which demonstrates a lot of the features LemLib has to offer
 */
void autonomous() {
    if (autonSelected && autonCategoryOptions[categorySelection + categorySelectionScrollAmount].autonCategoryFunctions[autonSelection + autonSelectionScrollAmount] != nullptr) {
	    autonCategoryOptions[categorySelection + categorySelectionScrollAmount].autonCategoryFunctions[autonSelection + autonSelectionScrollAmount]();
    }
}

/**
 * Runs in driver control
 */
void opcontrol() {
  //Temporary code

  //Permanent code
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	//All of the robot controls
	pros::Task robotControl([&] {
	  while (true) {
		motorControls({
			//Controls options for motors
			//remove entire line for no control of said motor
            .NA1 = std::nullopt,
            .NA2 = std::nullopt,
            .NA3 = std::nullopt,
            .NA4 = std::nullopt,
            .NA5 = std::nullopt,
            .NA6 = std::nullopt
		},{
			//Speed options for the motors
			//remove entire line for default speed of 100% for said motor
            .NA1 = 127,
            .NA2 = 127,
            .NA3 = 127
		});

        motorGroupControls({
			//Controls options for motor groups
			//remove entire line for no control of said motor group
            .NA1 = std::nullopt,
            .NA2 = std::nullopt,
            .NA3 = std::nullopt,
            .NA4 = std::nullopt,
            .NA5 = std::nullopt,
            .NA6 = std::nullopt

		},{
			//Speed options for the motor groups
			//remove entire line for default speed of 100% for said motor group
            .NA1 = 127,
            .NA2 = 127,
            .NA3 = 127
		});

		pneumaticControls({
            //Controls options for pneumatic
			//remove entire line for no control of said pneumatic
            .NA1 = std::nullopt,
            .NA2 = std::nullopt,
            .NA3 = std::nullopt,
            .NA4 = std::nullopt,
            .NA5 = std::nullopt,
            .NA6 = std::nullopt
        });
		//Delay for resources
		pros::delay(10);
	  }
	});
	//All of the driving code and pros/lemlib stuff
	while (true) {
		// gets joystick positions
        /*
        Leave button spot blank in this function |
        to null driver slow button               v
        */
		int leftY = drivetrainSpeedModifier() * master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int rightX = drivetrainSpeedModifier() * master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		// move the chassis with curvature drive
		chassis.arcade(leftY, rightX);
		// delay to save resources
		pros::delay(10);
	}
}