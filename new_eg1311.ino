#include <Servo.h>
int SERVO_PIN = 9;
int TRIG_PIN = 13;
int ECHO_PIN = 12;
int MOTOR_PINA1 = 7;
int MOTOR_PINA2 = 6;
int MOTOR_PINB1 = 5;
int MOTOR_PINB2 = 4;
int SERVO_HOME = 60;
int SERVO_EXTENDED = 180;
float SPEED_OF_SOUND = 0.0345;
float THRESHOLD_DIST = 15;
int STABLE_READINGS_REQUIRED = 5;
int low_distance_count = 0;
bool reached_wall = false;
Servo servo;

void setup() {
  pinMode(MOTOR_PINA1, OUTPUT);
  pinMode(MOTOR_PINA2,OUTPUT);
  pinMode(MOTOR_PINB1, OUTPUT);
  pinMode(MOTOR_PINB2,OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  digitalWrite(TRIG_PIN,LOW);
  pinMode(ECHO_PIN,INPUT);
  servo.attach(SERVO_PIN,700,2100);
  servo.write(SERVO_HOME);
  Serial.begin(9600); 
}

void loop() {
  digitalWrite(TRIG_PIN,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN,LOW);
  int microsecs = pulseIn(ECHO_PIN,HIGH);
  float cms = microsecs*SPEED_OF_SOUND/2;
  Serial.println(cms);
  if (cms > 5 && cms < THRESHOLD_DIST && !reached_wall) {
    low_distance_count++;
  }
  if (low_distance_count >= STABLE_READINGS_REQUIRED && !reached_wall) {
    reached_wall = true;
    digitalWrite(MOTOR_PINA1,LOW);
    digitalWrite(MOTOR_PINA2,LOW);
    digitalWrite(MOTOR_PINB1,LOW);
    digitalWrite(MOTOR_PINB2,LOW);
    delay(1500);
    servo.write(SERVO_EXTENDED);
    delay(1500);
    servo.write(SERVO_HOME);
    delay(750);
    digitalWrite(MOTOR_PINA1,LOW);
    digitalWrite(MOTOR_PINA2,HIGH);
    digitalWrite(MOTOR_PINB1,LOW);
    digitalWrite(MOTOR_PINB2,HIGH);
    delay(750);
    while(true) {
    }
  } else if (!reached_wall) {
    digitalWrite(MOTOR_PINA1,HIGH);
    digitalWrite(MOTOR_PINA2,LOW);
    digitalWrite(MOTOR_PINB1,HIGH);
    digitalWrite(MOTOR_PINB2,LOW);
  }
  delay(10);
}