
// ประกาศตัวแปรและฟังก์ชันก่อนใช้งาน
SemaphoreHandle_t dropbox_mutex;

void DropBoxLoop(void *pvParameters);

#define CHANNEL_DROP_RIGHT 1
#define CHANNEL_DROP_LEFT 2

volatile int dropbox_flag = 0;

//////// CUBE DROPPER CONFIGURATION ////////
// LEFT
int cube_dropper_left_closed = 99;
int cube_dropper_left_drop_1 = 0;
int cube_dropper_left_drop_2 = 58;

// RIGHT
int cube_dropper_right_closed = 86;
int cube_dropper_right_drop_1 = 57;
int cube_dropper_right_drop_2 = 2;
////////////////////////////////////////////

int cube_drop_duration = 650;

// SERVO SPEED CONFIGURATION
const int SERVO_STEP = 3;
const int SERVO_STEP_DELAY = 7;

////////////////////////////////////////////////////////////

void setupServo()
{
  servoWrite(CHANNEL_DROP_RIGHT, cube_dropper_right_closed);
  servoWrite(CHANNEL_DROP_LEFT, cube_dropper_left_closed);
}

void waitAB()
{
  while (true)
  {
    bool a = switchRead(A);
    bool b = switchRead(B);

    if (a && b)
    {
      delay(80);

      if (switchRead(A) && switchRead(B))
      {
        break;
      }
    }

    delay(10);
  }

  while (switchRead(A) || switchRead(B))
  {
    delay(10);
  }

  delay(100);
}

int calibrateCubeDropper(byte channel, int position, const char *label)
{
  Serial.println("Calibration: " + String(label));

  lcdClear();
  lcdPrintText(2, 35, "CALIBRATION", 0xf800);

  servoWrite(channel, position);

  unsigned long pressStart = 0;
  unsigned long lastAdjust = 0;

  const int STEP = 3;
  const int FIRST_DELAY = 300;
  const int REPEAT_DELAY = 100;

  while (true)
  {
    bool a = switchRead(A);
    bool b = switchRead(B);

    // กด A และ B เพื่อยืนยัน
    if (a && b)
    {
      waitAB();

      servoWrite(channel, position);

      Serial.println(String(label) + " COMPLETE: " + String(position));

      beep(50);
      delay(100);

      return position;
    }

    // กด A เพิ่มองศา
    if (a && !b)
    {
      if (pressStart == 0)
      {
        pressStart = millis();
        lastAdjust = millis();

        position += STEP;
        beep(20);
      }
      else if (millis() - pressStart >= FIRST_DELAY &&
               millis() - lastAdjust >= REPEAT_DELAY)
      {
        position += STEP;
        lastAdjust = millis();
      }

      position = constrain(position, 0, 180);
      servoWrite(channel, position);
    }

    // กด B ลดองศา
    else if (b && !a)
    {
      if (pressStart == 0)
      {
        pressStart = millis();
        lastAdjust = millis();

        position -= STEP;
        beep(20);
      }
      else if (millis() - pressStart >= FIRST_DELAY &&
               millis() - lastAdjust >= REPEAT_DELAY)
      {
        position -= STEP;
        lastAdjust = millis();
      }

      position = constrain(position, 0, 180);
      servoWrite(channel, position);
    }

    // ปล่อยปุ่ม
    else if (!a && !b)
    {
      pressStart = 0;
      lastAdjust = 0;
    }

    delay(10);
  }

  return position;
}

void assemblyMode()
{
  lcdClear();
  lcdSetTextSize(2);
  lcdPrintText(2, 35, "ASSEMBLY MODE", 0xf800);
  lcdPrintText(2, 65, " PRESS A + B", 0xf800);

  Serial.println("ASSEMBLY MODE - CALIBRATION");
  Serial.println("กดปุ่ม A และ B พร้อมกันเพื่อเริ่มการปรับตั้งค่า");

  waitAB();
  beep(50);

  // LEFT
  cube_dropper_left_closed = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_closed, "ตำแหน่งปิดซ้าย LEFT CLOSED");

  cube_dropper_left_drop_1 = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_drop_1, "ตำแหน่งปล่อยซ้ายช่อง 1 (นับจากขวาไปซ้าย)");

  cube_dropper_left_drop_2 = calibrateCubeDropper(CHANNEL_DROP_LEFT, cube_dropper_left_drop_2, "ตำแหน่งปล่อยซ้ายช่อง 2 (นับจากขวาไปซ้าย)");

  // RIGHT
  cube_dropper_right_closed = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_closed, "ตำแหน่งปิดขวา RIGHT CLOSED");

  cube_dropper_right_drop_1 = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_drop_1, "ตำแหน่งปล่อยขวาช่อง 1 (นับจากขวาไปซ้าย)");

  cube_dropper_right_drop_2 = calibrateCubeDropper(CHANNEL_DROP_RIGHT, cube_dropper_right_drop_2, "ตำแหน่งปล่อยขวาช่อง 2 (นับจากขวาไปซ้าย)");

  setupServo();

  lcdClear();
  lcdSetTextSize(2);
  lcdPrintText(31, 55, "COMPLETE", 0x07E0);

  // เสียงแจ้งเตือนเมื่อทำงานเสร็จ
  beep(50);
  delay(150);
  beep(50);
  delay(150);
  beep(100);

  Serial.println();
  Serial.println("//////// CUBE DROPPER CONFIGURATION ////////");

  Serial.println("// LEFT");
  Serial.println("int cube_dropper_left_closed = " + String(cube_dropper_left_closed) + ";");
  Serial.println("int cube_dropper_left_drop_1 = " + String(cube_dropper_left_drop_1) + ";");
  Serial.println("int cube_dropper_left_drop_2 = " + String(cube_dropper_left_drop_2) + ";");

  Serial.println("// RIGHT");
  Serial.println("int cube_dropper_right_closed = " + String(cube_dropper_right_closed) + ";");
  Serial.println("int cube_dropper_right_drop_1 = " + String(cube_dropper_right_drop_1) + ";");
  Serial.println("int cube_dropper_right_drop_2 = " + String(cube_dropper_right_drop_2) + ";");

  Serial.println("////////////////////////////////////////////");
}

void cubeDrop(byte channel, char slot)
{
  int position;
  int closed_position;

  if (channel == CHANNEL_DROP_RIGHT)
  {
    closed_position = cube_dropper_right_closed;

    switch (slot)
    {
      case '1':
        position = cube_dropper_right_drop_1;
        break;

      case '2':
        position = cube_dropper_right_drop_2;
        break;

      default:
        return;
    }
  }
  else if (channel == CHANNEL_DROP_LEFT)
  {
    closed_position = cube_dropper_left_closed;

    switch (slot)
    {
      case '1':
        position = cube_dropper_left_drop_1;
        break;

      case '2':
        position = cube_dropper_left_drop_2;
        break;

      default:
        return;
    }
  }
  else
  {
    return;
  }

  int current = closed_position;

  // ค่อย ๆ หมุนไปตำแหน่งปล่อย
  while (current != position)
  {
    if (position > current)
      current = min(current + SERVO_STEP, position);
    else
      current = max(current - SERVO_STEP, position);

    servoWrite(channel, current);
    vTaskDelay(pdMS_TO_TICKS(SERVO_STEP_DELAY));
  }

  // ค้างตำแหน่งปล่อย
  vTaskDelay(pdMS_TO_TICKS(cube_drop_duration));

  // ค่อย ๆ หมุนกลับตำแหน่งปิด
  while (current != closed_position)
  {
    if (closed_position > current)
      current = min(current + SERVO_STEP, closed_position);
    else
      current = max(current - SERVO_STEP, closed_position);

    servoWrite(channel, current);
    vTaskDelay(pdMS_TO_TICKS(SERVO_STEP_DELAY));
  }
}

void cubeDropLeft(char slot, bool set = false)
{
  if (set)
  {
    SetFront(30);
  }

  cubeDrop(CHANNEL_DROP_LEFT, slot);
}

void cubeDropRight(char slot, bool set = false)
{
  if (set)
  {
    SetFront(30);
  }

  cubeDrop(CHANNEL_DROP_RIGHT, slot);
}

void DropBoxLoop(void *pvParameters)
{
  while (true)
  {
    int command = 0;

    if (xSemaphoreTake(dropbox_mutex, 0) == pdTRUE)
    {
      command = dropbox_flag;
      dropbox_flag = 0;
      xSemaphoreGive(dropbox_mutex);
    }

    switch (command)
    {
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
    }

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}