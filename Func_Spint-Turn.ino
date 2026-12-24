struct TurnConfig {
  int min_speed;
  int max_speed;
  float kp;
  float kd;
  float small_angle_threshold;
  float stop_threshold;
  bool use_min_speed;
  bool stop_when_reached;
};

struct TurnMoveConfig {
  int min_speed;
  int max_speed;
  float kp;
  float kd;
  float small_angle_threshold;
  float stop_threshold;
  int relative_degree;
  byte mode;
};

void TurnMove(TurnMoveConfig config) {
  unsigned long timer_turn = 0;
  float previous_error = 0;

  float target_degree = current_degree + config.relative_degree;

  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;

  current_degree = target_degree;

  while (1) {
    float current_angle = angleRead(YAW);
    float error = target_degree - current_angle;

    if (error > 180) error -= 360;
    else if (error < -180) error += 360;

    float derivative = error - previous_error;
    int pd_value = (error * config.kp) + (derivative * config.kd);

    if (pd_value > config.max_speed) pd_value = config.max_speed;
    else if (pd_value < -config.max_speed) pd_value = -config.max_speed;

    if (error > config.stop_threshold &&
        error < config.small_angle_threshold) {

      if (config.mode == 0) motorWrite(config.min_speed, config.min_speed, 0, 0);
      else motorWrite(1, 0), motorWrite(2, -config.min_speed);

      timer_turn = millis();

    } else if (error < -config.stop_threshold &&
               error > -config.small_angle_threshold) {

      if (config.mode == 0) motorWrite(0, 0, config.min_speed, config.min_speed);
      else motorWrite(1, -config.min_speed), motorWrite(2, 0);

      timer_turn = millis();

    } else if (error >= -config.stop_threshold &&
               error <= config.stop_threshold) {

      motorStop();
      break;

    } else {

      if (config.mode == 0) {
        if (error <= 0) motorWrite(config.min_speed, config.min_speed, -pd_value, -pd_value);
        else motorWrite(pd_value, pd_value, config.min_speed, config.min_speed);
      } else {
        if (error <= 0) {
          motorWrite(1, pd_value);
          motorWrite(2, -20);
        } else {
          motorWrite(1, -20);
          motorWrite(2, -pd_value);
        }
      }

      timer_turn = millis();
    }

    previous_error = error;
  }
}

void TurnDegree(int relative_degree, TurnConfig config) {
  unsigned long timer_turn = 0;
  float previous_error = 0;

  float target_degree = current_degree + relative_degree;

  if (target_degree > 180) target_degree -= 360;
  if (target_degree < -180) target_degree += 360;

  current_degree = target_degree;

  while (1) {
    float current_angle = angleRead(YAW);
    float error = target_degree - current_angle;

    if (error > 180) error -= 360;
    else if (error < -180) error += 360;

    float derivative = error - previous_error;
    int pd_value = (error * config.kp) + (derivative * config.kd);

    if (pd_value > config.max_speed) pd_value = config.max_speed;
    else if (pd_value < -config.max_speed) pd_value = -config.max_speed;

    if (error > config.stop_threshold &&
        error < config.small_angle_threshold) {

      motorWrite(1, config.min_speed);
      motorWrite(2, -config.min_speed);
      timer_turn = millis();

    } else if (error < -config.stop_threshold &&
               error > -config.small_angle_threshold) {

      motorWrite(1, -config.min_speed);
      motorWrite(2, config.min_speed);
      timer_turn = millis();

    } else if (error >= -config.stop_threshold &&
               error <= config.stop_threshold) {

      motorStop();

      if (config.stop_when_reached) break;
      if (millis() - timer_turn >= 100) break;

    } else {

      motorWrite(1, pd_value);
      motorWrite(2, -pd_value);
      timer_turn = millis();
    }

    previous_error = error;
  }
}

// หมุนปกติ
void spinDegree(int degree) {
  TurnDegree(degree, {20, 100, 1.1, 1.0, 30, 1.0, true, false});
}

// หมุนช้า
void spinDegree_slow(int degree) {
  TurnDegree(degree, {20, 40, 1.2, 1.0, 30, 1.0, true, false});
}

// หมุนแบบ B
void spinDegreeB(int degree) {
  TurnDegree(degree, {35, 50, 2.0, 1.0, 30, 1.0, true, false});
}

// หมุนแบบ C
void spinDegreeC(int degree) {
  TurnDegree(degree, {30, 30, 3.0, 1.0, 30, 1.0, true, false});
}

void turnDegreeFront(int speedLeft, int speedRight) {
  int min_speed = min(speedLeft, speedRight);
  int max_speed = max(speedLeft, speedRight);

  int relative_degree = (speedLeft < speedRight) ? -90 : 90;

  TurnMove({
    min_speed,
    max_speed,
    2.8,
    0.1,
    20,
    9.75,
    relative_degree,
    0
  });
}

void turnDegreeBack(int relative_degree) {
  TurnMove({
    30,
    100,
    1.25,
    0.1,
    60,
    25.5,
    relative_degree,
    1
  });
}

void turnDegreeBack(int speedRight, int speedLeft) {
  int min_speed = min(speedLeft, speedRight);
  int max_speed = max(speedLeft, speedRight);

  int relative_degree = (speedLeft < speedRight) ? 90 : -90;

  TurnMove({
    min_speed,
    max_speed,
    2.8,
    0.1,
    20,
    9.75,
    relative_degree,
    0
  });
}
