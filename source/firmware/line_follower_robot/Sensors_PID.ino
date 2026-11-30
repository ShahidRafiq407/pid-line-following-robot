void readSensorsAndFollow() {
  int lo = !digitalRead(leftOuter);
  int li = !digitalRead(leftInner);
  int c  = !digitalRead(center);
  int ri = !digitalRead(rightInner);
  int ro = !digitalRead(rightOuter);

  int sum_values = lo + li + c + ri + ro;

  // Junction Detection
  if (sum_values >= 4) {
    if (!flagJunction) {
      flagJunction = true;
      handleRouting(); 
    }
  } else if (sum_values <= 2) {
    flagJunction = false;
  }

  // Extreme Bounds Logic
  if (lo == 1 && c == 0 && ro == 0) {
    driveMotors(-turnSpeed, turnSpeed); 
  }
  else if (ro == 1 && c == 0 && lo == 0) {
    driveMotors(turnSpeed, -turnSpeed); 
  }
  // PID Control
  else {
    int inner_sum = li + c + ri;
    int error = 0;

    if (inner_sum != 0) {
      error = ((li * -10) + (c * 0) + (ri * 10)) / inner_sum;
      
      int P = error;
      int D = error - lastError;
      int adjustment = (Kp * P) + (Kd * D);
      lastError = error;

      int leftSpeed = baseSpeed + adjustment;
      int rightSpeed = baseSpeed - adjustment;

      leftSpeed = constrain(leftSpeed, 0, 255);
      rightSpeed = constrain(rightSpeed, 0, 255);

      driveMotors(leftSpeed, rightSpeed);
    } 
    else {
      // Ramp par continuous motion maintain rakhne kliye coast forward
      driveMotors(baseSpeed, baseSpeed); 
    }
  }
}