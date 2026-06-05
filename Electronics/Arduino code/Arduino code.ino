const int steerPin = A0;
const int throttlePin = A1;

// Left Motor
const int ENA = 5;
const int IN1 = 8;
const int IN2 = 9;

// Right Motor
const int ENB = 6;
const int IN3 = 10;
const int IN4 = 11;

void setup()
{
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
}

void loop()
{
  int steer = analogRead(steerPin);
  int throttle = analogRead(throttlePin);

  int throttleOffset = throttle - 512;
  int steerOffset = steer - 512;

  int baseSpeed = map(abs(throttleOffset), 0, 512, 0, 255);
  int turnAmount = map(abs(steerOffset), 0, 512, 0, 120);

  int leftSpeed = baseSpeed;
  int rightSpeed = baseSpeed;

  if (steerOffset > 50) {      // Right turn
    rightSpeed -= turnAmount;
  }
  else if (steerOffset < -50) { // Left turn
    leftSpeed -= turnAmount;
  }

  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);

  if (throttleOffset > 50) {   // Forward

    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);

    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);

  }
  else if (throttleOffset < -50) { // Reverse

    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);

    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);

  }
  else { // Stop

    leftSpeed = 0;
    rightSpeed = 0;
  }

  analogWrite(ENA, leftSpeed);
  analogWrite(ENB, rightSpeed);

  delay(20);
}