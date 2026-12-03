// Dependenices
#include "Drivetrain.h"


void beginDrivetrain() {
  // Inversion Parts
  frontLeftMotor.setInverted(frontLeftInversion);
  frontRightMotor.setInverted(frontRightInversion);
  rearLeftMotor.setInverted(rearLeftInversion);
  rearRightMotor.setInverted(rearRightInversion);
}


void updateDrivetrain(float gamepadX, float gamepadY, float gamepadRotation, float movement_speed) {
  // Sets Axes
  float fieldPowerX = movement_speed * gamepadX;
  float fieldPowerY = movement_speed * gamepadY;
  float rotationPower = movement_speed * gamepadRotation;

  // Get robot heading (in radians) from the gyro
  float heading = NoU3.roll * ANGULAR_SCALE;

  // Send to helper method
  drivetrain.holonomicDrive(fieldPowerX, fieldPowerY, rotationPower);
}