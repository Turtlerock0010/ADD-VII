/*
Program: Archangel Code
Creation: June 1st, 2026
Contributors: Daniel Principe, Owen King, Yadhu Barath
Team: The Pink Fluffy Unicorns [83]
Use: The code that goes into Archangel
*/

// Library Dependencies
#include <PestoLink-Receive.h>
#include <Alfredo_NoU3.h>
#include <stdio.h>

// In-File Dependencies
#include "Constants.h"
#include "Drivetrain.h"

// Motor Functions Init
NoU_Motor intakeMotor(intakeMotorTerminal);
NoU_Motor kickerMotor(kickerMotorTerminal);
NoU_Motor shooterMotor(shooterMotorTerminal);
NoU_Motor rollerFloorMotor(rollerFloorMotorTerminal);

// Servo Functions Init
NoU_Servo hoodServo(hoodServoHeader);


// --- Variables ---
float measured_angle = 27.451;
float angular_scale = (5.0*2.0*PI) / measured_angle;
float movementSpeed = 1;
float turret_servo_angle = 0;
float hood_servo_angle = 0;
float shortestRecordedDistanceAngle = 0;
float shortestRecordedDistance = 0;
unsigned long time_at_flywheel_start = 0;

bool flyWheelTimeLatch = true;
bool is_flyWheelReady = false;
bool respinTurret = false;
bool freeTurret = true;
bool oppositeAgitatorDir = false;
bool is_Scanning = false;
bool is_Slow = false;

RobotState robot_state = RobotState::STANDBY;

// Functions
void hoodDistanceAdjustment(float recordedDistance) {
  hood_servo_angle = recordedDistance * linearHoodAngleMultiplier; // Change this based on field data!!!
  hood_servo_angle = constrain(hood_servo_angle, 0, 85);
  hoodServo.write(hood_servo_angle);
}


void setup() {
  PestoLink.begin("DeOrbit");
  Serial.begin(115200);

  NoU3.begin();
  NoU3.calibrateIMUs(); // this takes exactly one second. Do not move the robot during calibration.

  // Per Dependency Starts
  beginDrivetrain(); // Starts the drivetrain

  // Motor Flips
  kickerMotor.setInverted(false);
  shooterMotor.setInverted(true);
  intakeMotor.setInverted(false);
  rollerFloorMotor.setInverted(true);
}

void loop() {
  // Prints robot angle to serial
  //static unsigned long lastPrintTime = 0;
  //if (lastPrintTime + 100 < millis()){
  //  Serial.printf("gyro yaw (radians): %.3f\r\n", readDistanceCm());
  //  lastPrintTime = millis();
  //}

  // This measures your batteries voltage and sends it to PestoLink
  float batteryVoltage = NoU3.getBatteryVoltage();
  PestoLink.printBatteryVoltage(batteryVoltage);

  if (PestoLink.isConnected()) {
    // --- Robot Functions ---

    // Get robot heading (in radians) from the gyro
    float heading = NoU3.roll * ANGULAR_SCALE;
    //PestoLink.printfTerminal("Distance: %.3f\n", readDistanceCm());


    // --------------- STATE MACHINES ---------------

    // --------------- STATE MACHINES ---------------

    // State Machine Control Logic
    if (PestoLink.buttonHeld(RIGHT_TRIGGER_BUTTON) || PestoLink.keyHeld(Key::E)) {
      // SHOOT
      robot_state = RobotState::SHOOT;
    } else if (PestoLink.buttonHeld(LEFT_TRIGGER_BUTTON) || PestoLink.keyHeld(Key::Q)) {
      // INTAKE
      robot_state = RobotState::INTAKE;
    } else if (PestoLink.buttonHeld(LEFT_BUMPER_BUTTON) || PestoLink.keyHeld(Key::I)) {
      // OUTTAKE
      robot_state = RobotState::OUTTAKE;
    } else if (PestoLink.buttonHeld(RIGHT_BUMPER_BUTTON) || PestoLink.keyHeld(Key::Y)) {
      // JUGGLE
      robot_state = RobotState::JUGGLE;
    } else {
      // STANDBY
      robot_state = RobotState::STANDBY;
    }


    // State Machine Execution Logic
    switch (robot_state) {
      case RobotState::SHOOT:

        if (flyWheelTimeLatch) { // Gathers millis at first press
          flyWheelTimeLatch = false;
          time_at_flywheel_start = millis();
        }

        // Times the kicker after 1 second of button held to warm up the flywheel.
        if (millis() - time_at_flywheel_start >= 1500) {
          // When turret flywheel is at max RPM
          kickerMotor.set(1);
          rollerFloorMotor.set(.7);
        } else {
          // When turret flywheel is warming up
          kickerMotor.set(0);
          rollerFloorMotor.set(0);
        }

        shooterMotor.set(1);
        intakeMotor.set(0);
      
        break;

      case RobotState::INTAKE:
        shooterMotor.set(0);
        rollerFloorMotor.set(0);
        kickerMotor.set(0);
        intakeMotor.set(1);
        break;

      case RobotState::OUTTAKE:
        shooterMotor.set(0);
        rollerFloorMotor.set(0);
        kickerMotor.set(0);
        intakeMotor.set(-1);
        break;
      
      case RobotState::JUGGLE:
        shooterMotor.set(0);
        rollerFloorMotor.set(-1);
        kickerMotor.set(-1);
        intakeMotor.set(0);
        break;

      case RobotState::STANDBY:
      default:
        // General Motor Standby
        shooterMotor.set(0);
        rollerFloorMotor.set(0);
        kickerMotor.set(0);
        intakeMotor.set(0);

        // Flywheel Standby
        flyWheelTimeLatch = true;
        time_at_flywheel_start = 0;
        break;
    }

    // --------------- MICELANEOUS KEYBINDS ---------------




    updateDrivetrain(PestoLink.getAxis(0), PestoLink.getAxis(1), PestoLink.getAxis(2), movementSpeed);
    NoU3.setServiceLight(LIGHT_ENABLED);
  } else {
    updateDrivetrain(0, 0, 0,0);
    NoU3.setServiceLight(LIGHT_DISABLED);
  }
}