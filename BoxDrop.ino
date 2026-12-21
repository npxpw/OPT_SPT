#define CHANNEL_DROP_RIGHT 1
#define CHANNEL_DROP_LEFT  2

volatile int dropbox_flag = 0;

//////////////// CUBE DROPPER CONFIGURATION ////////////////

// RIGHT SERVO
int cube_dropper_right_closed = 31;
int cube_dropper_right_drop_1 = 31;
int cube_dropper_right_drop_2 = 31;
int cube_dropper_right_drop_all = 31;

// LEFT SERVO
int cube_dropper_left_closed = 28;
int cube_dropper_left_drop_1 = 28;
int cube_dropper_left_drop_2 = 28;
int cube_dropper_left_drop_all = 28;

int cube_drop_duration = 300;

////////////////////////////////////////////////////////////

SemaphoreHandle_t dropbox_mutex;

void cubeDrop(byte channel, char slot);
void cubeDropLeft(char slot);
void cubeDropRight(char slot);
void cubeDropAll();
void DropBoxLoop(void *pvParameters);

void setupServo() {
  servoWrite(CHANNEL_DROP_RIGHT, cube_dropper_right_closed);
  servoWrite(CHANNEL_DROP_LEFT, cube_dropper_left_closed);
}

void waitAB() {
  while (!(switchRead(A) && switchRead(B)));
  delay(120);

  while (switchRead(A) || switchRead(B));
  delay(120);
}

int calibrateCubeDropper(byte channel, int position, const char *label) {
  Serial.println("Calibration: " + String(label));

  servoWrite(channel, position);

  while (true) {
    bool a = switchRead(A);
    bool b = switchRead(B);

    if (a && b) {
      waitAB();
      return position;
    }

    if (a) {
      position++;
      beep(20);
    }
    else if (b) {
      position--;
      beep(20);
    }
    else {
      delay(20);
      continue;
    }

    position = constrain(position, 0, 180);
    servoWrite(channel, position);

    // รอจนปล่อยปุ่มก่อนรับคำสั่งใหม่
    while (switchRead(A) || switchRead(B)) {
      delay(10);
    }

    delay(100);
  }

  waitAB();
  return position;
}

void assemblyMode() {
  lcdClear();
  lcdSetTextSize(2);
  lcdPrintText(2, 35, "ASSEMBLY MODE", 0xf800);
  lcdPrintText(2, 65, " CUBE DROPPER", 0xf800);

  Serial.println("CUBE DROPPER CALIBRATION");
  waitAB();
  beep(50);

  // LEFT
  cube_dropper_left_closed = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_closed, "LEFT CLOSED");
  cube_dropper_left_drop_1 = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_drop_1, "LEFT DROP 1");
  cube_dropper_left_drop_2 = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_drop_2, "LEFT DROP 2");
  cube_dropper_left_drop_all = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_drop_all, "LEFT DROP ALL");

  // RIGHT
  cube_dropper_right_closed = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_closed, "RIGHT CLOSED");
  cube_dropper_right_drop_1 = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_drop_1, "RIGHT DROP 1");
  cube_dropper_right_drop_2 = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_drop_2, "RIGHT DROP 2");
  cube_dropper_right_drop_all = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_drop_all, "RIGHT DROP ALL");

  setupServo();

  lcdClear();
  lcdSetTextSize(2);
  lcdPrintText(31, 55, "COMPLETE", 0x07E0);

  beep(50);
  delay(50);
  beep(50);

  Serial.println();
  Serial.println("//////// CUBE DROPPER CONFIGURATION ////////");

  Serial.println("// LEFT");
  Serial.println("int cube_dropper_left_closed = " + String(cube_dropper_left_closed) + ";");
  Serial.println("int cube_dropper_left_drop_1 = " + String(cube_dropper_left_drop_1) + ";");
  Serial.println("int cube_dropper_left_drop_2 = " + String(cube_dropper_left_drop_2) + ";");
  Serial.println("int cube_dropper_left_drop_all = " + String(cube_dropper_left_drop_all) + ";");

  Serial.println("// RIGHT");
  Serial.println("int cube_dropper_right_closed = " + String(cube_dropper_right_closed) + ";");
  Serial.println("int cube_dropper_right_drop_1 = " + String(cube_dropper_right_drop_1) + ";");
  Serial.println("int cube_dropper_right_drop_2 = " + String(cube_dropper_right_drop_2) + ";");
  Serial.println("int cube_dropper_right_drop_all = " + String(cube_dropper_right_drop_all) + ";");

  Serial.println("////////////////////////////////////////////");
}

void DropBoxLoop(void *pvParameters) {
  while (true) {

    int command = 0;

    if (xSemaphoreTake(dropbox_mutex, 0) == pdTRUE) {
      command = dropbox_flag;
      dropbox_flag = 0;
      xSemaphoreGive(dropbox_mutex);
    }

    switch (command) {

      // LEFT
      case -1:
        cubeDropLeft('1');
        break;

      case 1:
        cubeDropLeft('2');
        break;

      // RIGHT
      case -2:
        cubeDropRight('1');
        break;

      case 2:
        cubeDropRight('2');
        break;

      // BOTH
      case -3:
      case 3:
        cubeDropAll();
        break;
    }

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

void cubeDrop(byte channel, char slot) {
  int position;
  int closed_position;

  if (channel == CHANNEL_DROP_RIGHT) {
    closed_position = cube_dropper_right_closed;

    switch (slot) {
      case '1':
        position = cube_dropper_right_drop_1;
        break;

      case '2':
        position = cube_dropper_right_drop_2;
        break;

      case 'a':
      case 'A':
        position = cube_dropper_right_drop_all;
        break;

      default:
        return;
    }
  }
  else if (channel == CHANNEL_DROP_LEFT) {
    closed_position = cube_dropper_left_closed;

    switch (slot) {
      case '1':
        position = cube_dropper_left_drop_1;
        break;

      case '2':
        position = cube_dropper_left_drop_2;
        break;

      case 'a':
      case 'A':
        position = cube_dropper_left_drop_all;
        break;

      default:
        return;
    }
  }
  else {
    return;
  }

  servoWrite(channel, position);
  vTaskDelay(pdMS_TO_TICKS(cube_drop_duration));

  servoWrite(channel, closed_position);
}

void cubeDropLeft(char slot) {
  cubeDrop(CHANNEL_DROP_LEFT, slot);
}

void cubeDropRight(char slot) {
  cubeDrop(CHANNEL_DROP_RIGHT, slot);
}

void cubeDropAll() {
  servoWrite(CHANNEL_DROP_LEFT, cube_dropper_left_drop_all);
  servoWrite(CHANNEL_DROP_RIGHT, cube_dropper_right_drop_all);

  vTaskDelay(pdMS_TO_TICKS(cube_drop_duration));

  setupServo();
}