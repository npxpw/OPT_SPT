
//////////////// MOVEMENT CORE //////////////////

void MoveYaw(int speed, bool forward, float kp, float kd,
             int max_correction, float &previous_error) {

  float error = current_degree - angleRead(YAW);

  if (error > 180) error -= 360;
  else if (error < -180) error += 360;

  float derivative = error - previous_error;
  int pd_value = (error * kp) + (derivative * kd);

  if (pd_value > max_correction) pd_value = max_correction;
  else if (pd_value < -max_correction) pd_value = -max_correction;

  int speed_left;
  int speed_right;

  if (forward) {
    speed_left = speed + pd_value;
    speed_right = speed - pd_value;
  } else {
    speed_left = speed - pd_value;
    speed_right = speed + pd_value;
  }

  motorWrite(1, forward ? speed_left : -speed_left);
  motorWrite(2, forward ? speed_right : -speed_right);

  previous_error = error;
}


void MoveTimed(int speed, float timer, bool forward,
               float kp, float kd,
               int min_speed, int max_speed,
               int ramp_up, int ramp_down,
               int max_correction,
               bool stop_at_end,
               float &previous_error) {

  int current_speed = min_speed;

  unsigned long timer_forward = millis();

  while (1) {

    unsigned long elapsed_time = millis() - timer_forward;
    float remaining_time = timer - elapsed_time;

    if (ramp_up > 0 && elapsed_time <= ramp_up) {

      current_speed = min_speed +
        (float)elapsed_time / ramp_up * (max_speed - min_speed);

    } else if (ramp_down > 0 && remaining_time <= ramp_down) {

      current_speed = min_speed +
        remaining_time / ramp_down * (max_speed - min_speed);

      if (current_speed < min_speed) current_speed = min_speed;

    } else {

      current_speed = max_speed;
    }

    MoveYaw(current_speed, forward, kp, kd,
            max_correction, previous_error);

    if (elapsed_time >= timer * power_factor) {

      if (stop_at_end) motorStop();

      break;
    }
  }
}


// ใช้สำหรับเรียก MoveTimed โดยกำหนดทิศทางจากเครื่องหมาย speed
void MoveTimedSigned(int speed, float timer,
                     float kp, float kd,
                     int max_correction,
                     float &previous_error) {

  bool forward = speed >= 0;
  int abs_speed = abs(speed);

  MoveTimed(
    abs_speed, timer, forward,
    kp, kd,
    abs_speed, abs_speed,
    0, 0,
    max_correction,
    true,
    previous_error
  );
}



//////////////// FORWARD //////////////////

void FF(int speed, float timer = 0,
        char select = '\0', float turnTimer = 0) {

  float kp = 2.8;
  float kd = 15.0;

  if (timer <= 0) {

    MoveYaw(speed, true, kp, kd, 80, previous_error_forward);

  } else {

    float previous_error = 0;

    MoveTimed(
      speed, timer, true,
      kp, kd,
      15, speed,
      250, 200,
      speed,
      true,
      previous_error
    );
  }

  if (select == 'L') {
    if (turnTimer > 0) LL(turnTimer);
    else spinDegree(-90);

  } else if (select == 'R') {
    if (turnTimer > 0) RR(turnTimer);
    else spinDegree(90);

  } else if (select == 'l') {
    if (turnTimer > 0) TL(turnTimer);
    else spinDegree_slow(-90);

  } else if (select == 'r') {
    if (turnTimer > 0) TR(turnTimer);
    else spinDegree_slow(90);
  }

  if (turnTimer > 0) delay(delayALL);
}


//////////////// BACKWARD //////////////////

void BB(int speed, float timer = 0,
        char select = '\0', float turnTimer = 0) {

  float kp = 2.8;
  float kd = 17.0;

  if (timer <= 0) {

    MoveYaw(speed, false, kp, kd, 80, previous_error_forward);

  } else {

    float previous_error = 0;

    MoveTimed(
      speed, timer, false,
      kp, kd,
      15, speed,
      200, 250,
      speed,
      true,
      previous_error
    );
  }

  if (select == 'L') {
    if (turnTimer > 0) LL(turnTimer);
    else spinDegree(-90);

  } else if (select == 'R') {
    if (turnTimer > 0) RR(turnTimer);
    else spinDegree(90);

  } else if (select == 'l') {
    if (turnTimer > 0) TL_B(turnTimer);
    else spinDegree_slow(-90);

  } else if (select == 'r') {
    if (turnTimer > 0) TR_B(turnTimer);
    else spinDegree_slow(90);
  }

  if (turnTimer > 0) delay(delayALL);
}



//////////////// FORWARD TURN //////////////////

void FF_turn(int speed, float timer, char select = '\0') {

  float kp = 2.8;
  float kd = 15.0;
  float previous_error = 0;

  MoveTimed(
    speed, timer, true,
    kp, kd,
    speed, speed,
    0, 0,
    speed,
    false,
    previous_error
  );

  if (select == 'L') {
    turnDegreeFront(10, 100);
  } else if (select == 'R') {
    turnDegreeFront(100, 10);
  }
}


//////////////// BACKWARD TURN //////////////////

void BB_turn(int speed, float timer, char select = '\0') {

  float kp = 2.8;
  float kd = 17.0;
  float previous_error = 0;

  MoveTimed(
    speed, timer, false,
    kp, kd,
    speed, speed,
    0, 0,
    speed,
    false,
    previous_error
  );

  if (select == 'L') {
    turnDegreeBack(10, 100);
  } else if (select == 'R') {
    turnDegreeBack(100, 10);
  }
}


//////////////// SET LINE CORE //////////////////

void SetLine(int speed, bool front) {

  previous_error_forward = 0;

  while (1) {

    readLine();

    if (front) {

      if (line_value[0] <= 50 && line_value[1] <= 50) {
        motorStop();
        break;
      }

      motorWrite(1, line_value[0] <= 50 ? -12 : speed);
      motorWrite(2, line_value[1] <= 50 ? -12 : speed);

    } else {

      if (line_value[3] <= 50 && line_value[2] <= 50) {
        motorStop();
        break;
      }

      motorWrite(2, line_value[2] <= 50 ? 12 : -speed);
      motorWrite(1, line_value[3] <= 50 ? 12 : -speed);
    }
  }

  delay(200);
  current_degree = angleRead(YAW);
}


//////////////// SET FRONT //////////////////

void SetFront(int speed, float timer = -1,
              char select = '\0', float turnTimer = -1) {

  SetLine(speed, true);

  if (timer >= 0) {

    delay(10);

    float previous_error = previous_error_forward;

    MoveTimedSigned(
      -speed, timer,
      3.5, 0.1,
      80,
      previous_error_forward
    );

    delay(delayALL);
  }

  if (turnTimer >= 0) {

    if (select == 'L') LL(turnTimer);
    else if (select == 'R') RR(turnTimer);

    delay(delayALL);

  } else if (timer >= 0) {

    if (select == 'L') spinDegree(-90);
    else if (select == 'R') spinDegree(90);
    else if (select == 'l') spinDegree_slow(-90);
    else if (select == 'r') spinDegree_slow(90);

    delay(delayALL);
  }
}


//////////////// SET BACK //////////////////

void SetBack(int speed, float timer = -1,
             char select = '\0', float turnTimer = -1) {

  SetLine(speed, false);

  if (timer >= 0) {

    delay(10);

    MoveTimedSigned(
      speed, timer,
      3.5, 0.1,
      80,
      previous_error_forward
    );

    delay(delayALL);
  }

  if (turnTimer >= 0) {

    if (select == 'L') LL(turnTimer);
    else if (select == 'R') RR(turnTimer);

    delay(delayALL);

  } else if (timer >= 0) {

    if (select == 'L') spinDegree(-90);
    else if (select == 'R') spinDegree(90);
    else if (select == 'l') spinDegree_slow(-90);
    else if (select == 'r') spinDegree_slow(90);

    delay(delayALL);
  }
}
