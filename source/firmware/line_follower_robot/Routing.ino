void handleRouting() {
  char action = currentPath[junctionCount];
  
  if (action == 'S') {
    // Intersections ko ignore kar k forward push dena taakay cross-line clear ho jaye
    driveMotors(baseSpeed, baseSpeed);
    delay(150); 
    junctionCount++;
  }
  else if (action == 'R') {
    driveMotors(turnSpeed, -turnSpeed);
    delay(150); // Blind turn to clear line
    while (true) {
      driveMotors(turnSpeed, -turnSpeed);
      if (!digitalRead(center) == 1) break;
    }
    junctionCount++;
  }
  else if (action == 'L') {
    driveMotors(-turnSpeed, turnSpeed);
    delay(150); // Blind turn to clear line
    while (true) {
      driveMotors(-turnSpeed, turnSpeed);
      if (!digitalRead(center) == 1) break;
    }
    junctionCount++;
  }
  else if (action == 'P') {
    display.clearDisplay();
    display.setCursor(0,0);
    display.println("MISSION SUCCESS!");
    display.println("PARKED.");
    display.display();
    while (true) {
      driveMotors(0, 0);
    }
  }
}