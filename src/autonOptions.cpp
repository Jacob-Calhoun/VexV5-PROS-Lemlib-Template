#include "autonOptions.hpp"
#include "autons.hpp"
#include <array>

// Auton names
    std::array<std::string, autonCategoryAmounts::redAutonRouteAmount> redAutons = {
        "Red side 1",
        "Red side 2",
        "Red side 3"
    };

    std::array<std::string, autonCategoryAmounts::blueAutonRouteAmount> blueAutons = {
        //Set to name of corresponding function
        "Blue side 1",
        "Blue side 2",
        "Blue side 3"
    };

    std::array<std::string, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutons = {
        //Set to name of corresponding function
        "Skills 1",
        "Skills 2",
        "Skills 3"
    };

    std::array<std::string, autonCategoryAmounts::testingAutonRouteAmount> testingAutons = {
        //Set to name of corresponding function
        "Testing 1",
        "Testing 2",
        "Testing 3"
    };

// Auton pointers
    std::array<functionPointer, autonCategoryAmounts::redAutonRouteAmount> autonRedFunctions = {
        //Set to name of corresponding function
        redSide1,
        redSide2,
        redSide3
    };

    std::array<functionPointer, autonCategoryAmounts::blueAutonRouteAmount> autonBlueFunctions = {
        //Set to name of corresponding function
        blueSide1,
        blueSide2,
        blueSide3
    };

    std::array<functionPointer, autonCategoryAmounts::skillsAutonRouteAmount> autonSkillsFunctions = {
        //Set to name of corresponding function
        skills1,
        skills2,
        skills3
    };

    std::array<functionPointer, autonCategoryAmounts::testingAutonRouteAmount> autonTestingFunctions = {
        //Set to name of corresponding function
        testing1,
        testing2,
        testing3
    };
