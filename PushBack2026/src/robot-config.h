#ifndef ROBOT_CONFIG_H
#define ROBOT_CONFIG_H

#include "vex.h" // 必ず最初にVEXの標準ヘッダーをインクルード

using namespace vex;

// デバイスの外部参照
extern brain Brain;
extern controller Controller1;
extern motor_group LeftDriveSmart;
extern motor_group RightDriveSmart;
extern motor_group DriveSmart;
extern motor a_b;
extern motor arm_r; // 名前を変更
extern motor arm_l;
extern motor_group ArmSmart;
extern digital_out AirBomp;
// 初期化関数の宣言
void vexcodeInit();

#endif // ROBOT_CONFIG_H
