#include "robot-config.h"


void move(double distance, double distanceCorrection) {
  const double wheelDiameter = 82.55; // ホイール直径 (mm)
  const double wheelCircumference = M_PI * wheelDiameter; // 周囲長 (mm)


  double rotations = (distance / wheelCircumference) * distanceCorrection;

  if (distance > 0) {
    // 前進
    DriveSmart.spinFor(forward, rotations, rotationUnits::rev, true);
  } else {
    // 後退
    DriveSmart.spinFor(reverse, -rotations, rotationUnits::rev, true);
  }
}


// 左または右回転の関数
void rotate(double degrees, double rotationCorrection) {
  const double trackWidth = 380.0; // トラック幅 (mm)
  const double wheelDiameter = 82.55; // ホイール直径 (mm)
  const double wheelCircumference = M_PI * wheelDiameter; // 周囲長 (mm)

  double arcLength = (trackWidth * M_PI * degrees / 360.0) / wheelCircumference; // 必要な回転数
  double correctedRotations = arcLength * rotationCorrection;

  if (degrees > 0) { // 左回転
    // 左右モーターを同時に動作
    LeftDriveSmart.spinFor(reverse, correctedRotations, rotationUnits::rev, false);
    RightDriveSmart.spinFor(forward, correctedRotations, rotationUnits::rev, true);
  } else { // 右回転
    // 右回転動作
    LeftDriveSmart.spinFor(forward, -correctedRotations, rotationUnits::rev, true);
    RightDriveSmart.spinFor(reverse, -correctedRotations, rotationUnits::rev, false);
  }
  wait(1000, msec); // 動作後の待機
}

// AirBompの操作関数
void setAirBomp(bool state) {
  AirBomp.set(state);
  wait(200, msec); // 動作後の待機
}

// 秒待つ関数
void waitSeconds(double seconds) {
  wait(seconds, sec); // 指定された秒数だけ待つ
}

// a_bモーターを指定秒数動作させる関数
void operateABMotor(double seconds, directionType direction = forward) {
  a_b.setVelocity(100, percent);  // モーター速度を100%に設定
  a_b.spin(direction);            // 指定された方向にモーターを動作
  waitSeconds(seconds);           // 指定秒数待つ
  a_b.stop();                     // モーターを停止
}

