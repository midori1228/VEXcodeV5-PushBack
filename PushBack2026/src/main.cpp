#include "robot-config.h"
#include "Automous.h"
using namespace vex;

// Competitiozn インスタンス
competition Competition;

// プリオートノマス関数 (Pre-autonomous function)
void pre_auton(void) {
  // 初期化処理 (Initialization process)
  vexcodeInit();
  Brain.Screen.print("Pre-autonomous initialized.");
}

// 自律モード (Autonomous mode)
void autonomous(void) {
  DriveSmart.stop(brakeType::brake);
  ArmSmart.stop(brakeType::brake);
  a_b.stop(brakeType::brake);
  // 最大トルクとブレーキモードを設定 (Set maximum torque and brake mode)
  LeftDriveSmart.setMaxTorque(100, percent);
  RightDriveSmart.setMaxTorque(100, percent);
  LeftDriveSmart.setStopping(hold);
  RightDriveSmart.setStopping(hold);

  // モーター速度を50%に設定 (Set motor velocity to 50%)
  LeftDriveSmart.setVelocity(50, percent);
  RightDriveSmart.setVelocity(50, percent);

  // 補正係数 (Correction factors)
  const double distanceCorrection = 0.421; // 距離補正係数 (Distance correction factor)
  const double rotationCorrection = 0.55;  // 回転補正係数 (Rotation correction factor)

  
}

// ユーザーコントロールモード (User control mode)
void usercontrol(void) {
  while (1) {
    // エアポンプ操作 (Air pump control)
    if (Controller1.ButtonX.pressing()) {
      AirBomp.set(true); // エアポンプをオン (Turn air pump on)
    } else if (Controller1.ButtonY.pressing()) {
      AirBomp.set(false); // エアポンプをオフ (Turn air pump off)
    }

    // アームモーター操作 (Arm motor control)
    if (Controller1.ButtonR1.pressing()) {
      a_b.setVelocity(100, percent);
      a_b.spin(forward); // 前進方向に動作 (Spin forward)
    } else if (Controller1.ButtonR2.pressing()) {
      a_b.setVelocity(100, percent);
      a_b.spin(reverse); // 逆方向に動作 (Spin reverse)
    } else {
      a_b.stop(); // 停止 (Stop)
    }

    // ポート1モーター操作 (Port 1 motor control)
    if (Controller1.ButtonL1.pressing()) {
      ArmSmart.setVelocity(100, percent);
      ArmSmart.spin(forward); // 前進方向に動作 (Spin forward)
    } else if (Controller1.ButtonL2.pressing()) {
      ArmSmart.setVelocity(100, percent);
      ArmSmart.spin(reverse); // 逆方向に動作 (Spin reverse)
    } else {
      ArmSmart.stop(); // 停止 (Stop)
    }

    // ドライブトレイン操作 (Drivetrain control)
    int drivetrainLeftSideSpeed = Controller1.Axis3.position() + Controller1.Axis1.position();
    int drivetrainRightSideSpeed = Controller1.Axis3.position() - Controller1.Axis1.position();

    // 左側デッドバンドチェック (Left side deadband check)
    if (abs(drivetrainLeftSideSpeed) > 5) {
      LeftDriveSmart.setVelocity(drivetrainLeftSideSpeed, percent);
      LeftDriveSmart.spin(forward);
    } else {
      LeftDriveSmart.stop();
    }

    // 右側デッドバンドチェック (Right side deadband check)
    if (abs(drivetrainRightSideSpeed) > 5) {
      RightDriveSmart.setVelocity(drivetrainRightSideSpeed, percent);
      RightDriveSmart.spin(forward);
    } else {
      RightDriveSmart.stop();
    }

    wait(20, msec); // メインループ内で適切に待機 (Ensure appropriate delay in the main loop)
  }
}

// メイン関数 (Main function)
int main() {
  // コンペティションのコールバック設定 (Competition callbacks setup)
  Competition.autonomous(autonomous);
  Competition.drivercontrol(usercontrol);

  // プリオートノマス関数を実行 (Run pre-autonomous function)
  pre_auton();

  // メインループ（必要に応じて処理を追加） (Main loop for additional processing)
  while (true) {
    wait(100, msec);
  }
}
