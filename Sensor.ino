#define TCS34725_ADDRESS     0x29
#define TCS34725_COMMAND_BIT 0x80

uint16_t color_r = 0;
uint16_t color_g = 0;
uint16_t color_b = 0;
uint16_t color_c = 0;

//////////////// COLOR SENSOR ////////////////

bool write8(TwoWire& wire, uint8_t reg, uint8_t value)
{
  wire.beginTransmission(TCS34725_ADDRESS);
  wire.write(TCS34725_COMMAND_BIT | reg);
  wire.write(value);

  return wire.endTransmission() == 0;
}

bool read16(TwoWire& wire, uint8_t reg, uint16_t& value)
{
  wire.beginTransmission(TCS34725_ADDRESS);
  wire.write(TCS34725_COMMAND_BIT | 0x20 | reg);

  if (wire.endTransmission(false) != 0)
    return false;

  if (wire.requestFrom(TCS34725_ADDRESS, 2) != 2)
    return false;

  value = wire.read();
  value |= (uint16_t)wire.read() << 8;

  return true;
}

bool initSensor(TwoWire& wire)
{
  if (!write8(wire, 0x00, 0x01)) return false;
  delay(3);

  if (!write8(wire, 0x01, 0xD5)) return false;
  if (!write8(wire, 0x0F, 0x01)) return false;
  if (!write8(wire, 0x00, 0x03)) return false;

  delay(110);

  return true;
}

bool setupSensor()
{
  if (!initSensor(Wire))
  {
    Serial.println("TCS34725 NOT FOUND OR INIT FAILED");
    return false;
  }

  Serial.println("TCS34725 READY");
  return true;
}

bool readColor()
{
  uint16_t r, g, b, c;

  if (!read16(Wire, 0x14, c)) return false;
  if (!read16(Wire, 0x16, r)) return false;
  if (!read16(Wire, 0x18, g)) return false;
  if (!read16(Wire, 0x1A, b)) return false;

  color_r = r;
  color_g = g;
  color_b = b;
  color_c = c;

  return true;
}

//////////////// COLOR SENSOR TEST ////////////////

void testColorSensor()
{
  if (!setupSensor())
    return;

  Serial.println("===== COLOR SENSOR TEST =====");

  while (1)
  {
    if (readColor())
    {
      Serial.printf(
        "R: %u | G: %u | B: %u | C: %u\n",
        color_r, color_g, color_b, color_c
      );
    }
    else
    {
      Serial.println("COLOR READ FAILED");
    }

    delay(110);
  }
}

void readLine()
{
  for (byte i = 0; i < 4; i++)
  {
    line_value[i] = map(adcRead(i), sensor_min[i], sensor_max[i], 0, 100);
    if (line_value[i] < 0)
      line_value[i] = 0;
    else if (line_value[i] > 100)
      line_value[i] = 100;
  }
}

void ShowValue_Sensor()
{
  lcdClear();
  while (1)
  {
    int num_sensor = 4;
    int sensor_values[num_sensor];
    for (int i = 0; i < num_sensor; i++)
    {
      sensor_values[i] = adcRead(i);
    }
    lcdDrawChart(sensor_values, num_sensor);
  }
}

float getThreshold(int sensitivity, float min_val, float max_val)
{
  return max_val - (sensitivity / 100.0f) * (max_val - min_val);
}

void check_switchMode()
{
  if (switchRead(A))
  {
    while (switchRead(A))
    {
      delay(10);
    }

    while (1)
    {
      lcdSetTextSize(2);
      lcdPrintText(2, 35, "  ASSEMBLY   ", 0xf800);
      lcdPrintText(2, 65, "    MODE     ", 0xf800);

      lcdSetTextSize(1);
      lcdPrintText(2, 118, "   PRESS A+B   ", 0xf800);

      if (switchRead(A) && switchRead(B))
      {
        beep(50);
        delay(50);
        beep(50);

        while (switchRead(A) || switchRead(B))
        {
          delay(10);
        }

        assemblyMode();
        break;
      }

      delay(200);
    }
  }
}

void STOP()
{
  motorStop();
  while (!switchRead(A) && !switchRead(B))
  {
    delay(100);
  }
  setAngleOffset();
  current_degree = 0;
  delay(500);
}
void START()
{
  motorStop();
  while (!switchRead(A) && !switchRead(B))
  {
    delay(100);
  }
  setAngleOffset();
  current_degree = 0;
}