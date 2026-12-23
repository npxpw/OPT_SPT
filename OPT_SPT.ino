#include <PTBOTAtomVX.h>
#include <ESP32Encoder.h>
#include <SoftI2C.h>

// ประกาศตัวแปรและฟังก์ชันก่อนใช้งาน
SemaphoreHandle_t dropbox_mutex;

void DropBoxLoop(void *pvParameters);
void cubeDrop(byte channel, char slot);
void cubeDropLeft(char slot);
void cubeDropRight(char slot);

#define NO_SWITCH_LR 0
#define NO 0
#define SWITCH_LR 1
#define LR 1
#define SWITCH_RL 2
#define RL 2
#define RUN_IN_BACKGROUND 0
#define RUN 0
#define WAIT_UNTIL_DONE 1
#define WAIT 1

/* ค่าเซ็นเซอร์ตรวจจับเส้น */
//                   S0   S1   S2   S3
int sensor_min[] = { 90, 90, 100, 160 };    //  ค่าสีดำ
int sensor_max[] = { 570, 560, 680, 930 };  // ค่าสีขาว

float power_factor = 1.0;
int line_value[] = { 0, 0, 0, 0, 0, 0, 0, 0 };
float current_degree = 0;
float previous_error_forward = 0;
byte servo_pin[] = { 6, 5, 4, 0, 1, 2, 3 };

long delayALL = 100;

void setup() {
  Serial.begin(115200);
  initialize();

  setupServo();

  dropbox_mutex = xSemaphoreCreateMutex();

if (dropbox_mutex != NULL) {
  xTaskCreatePinnedToCore(
    DropBoxLoop,
    "DropBoxLoop",
    2048,
    NULL,
    1,
    NULL,
    1
  );
}

  /////////////////////////// เปิดอ่านค่า เซนเซอร์ ///////////////////////////
  assemblyMode();                             // ประกอบ และปรับค่า Servo
  // ShowValue_Sensor();                         // โชว์ค่าเซ็นเซอร์ตรวจจับเส้น
  // calibrateIMU();                             // Calibrate เซ็นเซอร์ไจโร
  ////////////////////////////////////////////////////////////////////////

}

void loop() {
  START();

  Box1();  // ออกจากจุดสตาร์ท ไปหยิบกระป๋อง และไปวางแท่นที่ 1
  // Box2();  // ไปหยิบกระป๋อง และไปวางแท่นที่ 2
  // Box3();  // ไปหยิบกระป๋อง และไปวางแท่นที่ 3
  // Box4();        // ไปหยิบกระป๋อง และไปวางแท่นที่ 4 (ถ้ามี)
  // EndMission();  // เสร็จแล้ววิ่งไปจุดจบ
}