/*
 * Line Follower Bot - 5 Sensor Array
 * Simple logic based implementation
 */

// Sensor pins
#define SENSOR_1 2  
#define SENSOR_2 3  
#define SENSOR_3 4  
#define SENSOR_4 5  
#define SENSOR_5 6  

// Motor driver pins
#define LEFT_IN1 8
#define LEFT_IN2 9
#define LEFT_PWM 10

#define RIGHT_IN1 11
#define RIGHT_IN2 12
#define RIGHT_PWM 7

// Speed settings - adjust these based on your bot
#define NORMAL_SPEED 150
#define TURN_SPEED 100
#define FAST_SPEED 200

int s1, s2, s3, s4, s5;
int lastTurn = 0;  // remembers which way we turned last
unsigned long lastLineTime = 0;

void setup() {
  Serial.begin(9600);
  
  pinMode(SENSOR_1, INPUT);
  pinMode(SENSOR_2, INPUT);
  pinMode(SENSOR_3, INPUT);
  pinMode(SENSOR_4, INPUT);
  pinMode(SENSOR_5, INPUT);
  
  pinMode(LEFT_IN1, OUTPUT);
  pinMode(LEFT_IN2, OUTPUT);
  pinMode(LEFT_PWM, OUTPUT);
  pinMode(RIGHT_IN1, OUTPUT);
  pinMode(RIGHT_IN2, OUTPUT);
  pinMode(RIGHT_PWM, OUTPUT);
  
  stop();
  
  Serial.println("Line Follower Bot Ready");
  Serial.println("Starting in 3 seconds...");
  delay(3000);
}

void loop() {
  readSensors();
  decide();
  delay(10);
}

void readSensors() {
  s1 = digitalRead(SENSOR_1);
  s2 = digitalRead(SENSOR_2);
  s3 = digitalRead(SENSOR_3);
  s4 = digitalRead(SENSOR_4);
  s5 = digitalRead(SENSOR_5);
}

void decide() {
  // check if we can see the line
  if(s1==0 || s2==0 || s3==0 || s4==0 || s5==0) {
    lastLineTime = millis();
  }
  
  // line is centered
  if(s1==1 && s2==1 && s3==0 && s4==1 && s5==1) {
    forward();
    lastTurn = 0;
  }
  
  // slightly left
  else if(s1==1 && s2==0 && s3==0 && s4==1 && s5==1) {
    slightLeft();
    lastTurn = -1;
  }
  else if(s1==1 && s2==0 && s3==1 && s4==1 && s5==1) {
    slightLeft();
    lastTurn = -1;
  }
  
  // slightly right
  else if(s1==1 && s2==1 && s3==0 && s4==0 && s5==1) {
    slightRight();
    lastTurn = 1;
  }
  else if(s1==1 && s2==1 && s3==1 && s4==0 && s5==1) {
    slightRight();
    lastTurn = 1;
  }
  
  // hard left
  else if(s1==0 && s2==0 && s3==1 && s4==1 && s5==1) {
    hardLeft();
    lastTurn = -1;
  }
  else if(s1==0 && s2==1 && s3==1 && s4==1 && s5==1) {
    hardLeft();
    lastTurn = -1;
  }
  else if(s1==0 && s2==0 && s3==0 && s4==1 && s5==1) {
    hardLeft();
    lastTurn = -1;
  }
  
  // hard right
  else if(s1==1 && s2==1 && s3==1 && s4==0 && s5==0) {
    hardRight();
    lastTurn = 1;
  }
  else if(s1==1 && s2==1 && s3==1 && s4==1 && s5==0) {
    hardRight();
    lastTurn = 1;
  }
  else if(s1==1 && s2==1 && s3==0 && s4==0 && s5==0) {
    hardRight();
    lastTurn = 1;
  }
  
  // all sensors see line
  else if(s1==0 && s2==0 && s3==0 && s4==0 && s5==0) {
    forward();
  }
  
  // lost the line
  else if(s1==1 && s2==1 && s3==1 && s4==1 && s5==1) {
    if(millis() - lastLineTime < 1000) {
      // try to find it
      if(lastTurn < 0) hardLeft();
      else if(lastTurn > 0) hardRight();
      else forward();
    } else {
      stop();
    }
  }
  
  // some other pattern
  else {
    forward();
  }
}

void forward() {
  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);
  analogWrite(LEFT_PWM, NORMAL_SPEED);
  
  digitalWrite(RIGHT_IN1, HIGH);
  digitalWrite(RIGHT_IN2, LOW);
  analogWrite(RIGHT_PWM, NORMAL_SPEED);
}

void slightLeft() {
  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);
  analogWrite(LEFT_PWM, TURN_SPEED);
  
  digitalWrite(RIGHT_IN1, HIGH);
  digitalWrite(RIGHT_IN2, LOW);
  analogWrite(RIGHT_PWM, NORMAL_SPEED);
}

void slightRight() {
  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);
  analogWrite(LEFT_PWM, NORMAL_SPEED);
  
  digitalWrite(RIGHT_IN1, HIGH);
  digitalWrite(RIGHT_IN2, LOW);
  analogWrite(RIGHT_PWM, TURN_SPEED);
}

void hardLeft() {
  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, HIGH);
  analogWrite(LEFT_PWM, TURN_SPEED);
  
  digitalWrite(RIGHT_IN1, HIGH);
  digitalWrite(RIGHT_IN2, LOW);
  analogWrite(RIGHT_PWM, FAST_SPEED);
}

void hardRight() {
  digitalWrite(LEFT_IN1, HIGH);
  digitalWrite(LEFT_IN2, LOW);
  analogWrite(LEFT_PWM, FAST_SPEED);
  
  digitalWrite(RIGHT_IN1, LOW);
  digitalWrite(RIGHT_IN2, HIGH);
  analogWrite(RIGHT_PWM, TURN_SPEED);
}

void stop() {
  digitalWrite(LEFT_IN1, LOW);
  digitalWrite(LEFT_IN2, LOW);
  analogWrite(LEFT_PWM, 0);
  
  digitalWrite(RIGHT_IN1, LOW);
  digitalWrite(RIGHT_IN2, LOW);
  analogWrite(RIGHT_PWM, 0);
}