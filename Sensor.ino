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