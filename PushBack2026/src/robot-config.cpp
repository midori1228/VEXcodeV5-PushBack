#include "robot-config.h"

using namespace vex;

// Brain インスタンス
brain Brain;

// デバイス定義
controller Controller1 = controller(primary);

motor lb = motor(PORT11, ratio18_1, true); // 左後部モーター
motor lm = motor(PORT1, ratio18_1, true);  // 左中央モーター
motor lf = motor(PORT2, ratio18_1, true);  // 左前部モーター
motor_group LeftDriveSmart = motor_group(lb, lm, lf);

motor rb = motor(PORT20, ratio18_1, false); // 右後部モーター
motor rm = motor(PORT10, ratio18_1, false); // 右中央モーター
motor rf = motor(PORT9, ratio18_1, false); // 右前部モーター
motor_group RightDriveSmart = motor_group(rb, rm, rf);
motor_group DriveSmart = motor_group(lb,lm,lf,rb,rm,rf);
motor a_b = motor(PORT15, ratio18_1, true); // アームモーター
motor arm_l = motor(PORT12, ratio6_1, false); // 追加：ポート1のモーター
motor arm_r = motor(PORT18, ratio6_1, true);
motor_group ArmSmart = motor_group(arm_l,arm_r);
digital_out AirBomp(Brain.ThreeWirePort.A);        // エアポンプ

// 初期化関数
void vexcodeInit() {
  // 必要に応じて初期化処理を記述
}
