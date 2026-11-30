void driveMotors(int leftPWM, int rightPWM) {
  if (leftPWM >= 0) {
    digitalWrite(leftMotorFwd, HIGH);
    digitalWrite(leftMotorBwd, LOW);
    analogWrite(leftMotorPWM, leftPWM);
  } else {
    digitalWrite(leftMotorFwd, LOW);
    digitalWrite(leftMotorBwd, HIGH);
    analogWrite(leftMotorPWM, -leftPWM); 
  }

  if (rightPWM >= 0) {
    digitalWrite(rightMotorFwd, HIGH);
    digitalWrite(rightMotorBwd, LOW);
    analogWrite(rightMotorPWM, rightPWM);
  } else {
    digitalWrite(rightMotorFwd, LOW);
    digitalWrite(rightMotorBwd, HIGH);
    analogWrite(rightMotorPWM, -rightPWM); 
  }
}