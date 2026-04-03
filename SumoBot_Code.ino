/*
SumoRobot Code 
By: Harman Bawa

An autonomous sumo robot built on ATmega328P with custom PCB and sensor 
driven motor control 
*/

//importing libraries 
#include <LCD-I2C.h>
#include <Wire.h>
#include <Servo.h>
 
//creating a servo object and setting a starting position integer pos
Servo myservo; 
int pos =0; 

//Back Sonar Sensor 
#define trigBack A0
#define echoBack A1

//Front Sonar Sensor 
#define trigFront A2
#define echoFront A3

//Motor Inputs 
#define m1 4
#define m2 5
#define m3 2
#define m4 1

//Motor Speed Control
#define m1spd 6
#define m2spd 3

//Line Sensor 
#define lineSensor 7

//boolean to check wether switch button is pressed or not 
bool buttonPressed = false;

//Switch Button
#define sws 8

//lcd screen setup 
LCD_I2C lcd(0x27, 16, 2);

//void setup
void setup() {
    //LCD 
    Wire.begin();
    lcd.begin(&Wire);
    lcd.display();
    lcd.backlight();

    //Sonar Sensors 
    pinMode(trigFront,OUTPUT); 
    pinMode(echoFront,INPUT);
    pinMode(trigBack,OUTPUT); 
    pinMode(echoBack,INPUT);

    //Motor Outputs 
    pinMode(m1,OUTPUT); 
    pinMode(m2,OUTPUT); 
    pinMode(m3,OUTPUT); 
    pinMode(m4,OUTPUT); 
    //Motor Speed Control 
    pinMode(m1spd,OUTPUT); 
    pinMode(m2spd,OUTPUT);

    //Line Sensor 
    pinMode(lineSensor,INPUT); 

    //Switch Button
    pinMode(sws,INPUT);

    //attaching servo object to a pin
    myservo.attach(9); 
    
    //clearing lcd and making sure motors are all stopped at start 
    lcd.clear();
    stop();

    //while button isn't pressed, program keeps checking wether button is pressed 
    while(buttonPressed==false){
      pressSWS();
    }
}

//pressSWS method
void pressSWS(){
  if(digitalRead(sws)==LOW){
    //Contact Bounce
    delay(5); 
    //while button is low, do nothing
    while(digitalRead(sws)==LOW){}
    //once button is let go, do a countdown from 5 to 0
    for(int i=0;i<5;i++){
      lcd.clear(); 
      lcd.print(i); 
      delay(1000); 
    }
    //bool buttonPressed is set to true 
    buttonPressed = true;
  }
}

//void loop
void loop(){
  //when buttonPressed is false, servo is turned to 90 degrees 
  if(buttonPressed==false){
    turnServo(90);
  } 

  //when buttonPressed is true the following occurs 
  if(buttonPressed==true){

  //Distance from the sonar sensors are stored in these variables 
  long distanceFront = getDistance(trigFront,echoFront); 
  long distanceBack = getDistance(trigBack,echoBack); 

  //boolean's to detect where the opponent is found
  bool opponentInFront = opponentDetected(distanceFront); 
  bool opponentInBack = opponentDetected(distanceBack); 

  //if outOfBounds is true, lcd is cleared and avoid() method is called 
  if(outOfBounds()){
    lcd.clear(); 
    avoid(distanceFront, distanceBack); 
  }
  //when opponent is only detected from the front sonar 
  //the following occurs 
  else if(opponentInFront && !opponentInBack){
    destroy(distanceFront, distanceBack); 
  }
  //when opponent is only detected from the back sonar
  //the following occurs 
  else if(!opponentInFront && opponentInBack){ 
    //lcd prints "Turning to Back"
    //and "Enemy detected"  
    lcd.clear(); 
    lcd.print("Turning to Back"); 
    lcd.setCursor(1,0); 
    lcd.print("ENEMY DETECTED");
    lcd.setCursor(0,1); 
    lcd.print("--*+*--");
    //sumo turns 180 degrees to the opponent 
    //to face front sonar towards them 
    turnRobot(180,"cw",225,255); 
  }
  //when none of the above occurs
  //the following occurs 
  else{
    //lcd is cleared and seek method is called 
    lcd.clear(); 
    seek(distanceFront, distanceBack); 
  }
  }
}

     
//opponentDetected method 
boolean opponentDetected(long distance){
  //returns true when opponent is detected 
  //within 0 to 45 cm of either sonar sensors 
  if(distance>0&&distance<=45){
    return true;
  }
  else{
    return false; 
  }
}

//destroy method takes in front/back distances
void destroy(long distanceFront, long distanceBack){
  //lcd prints "Destroying" and front/back distances 
  lcd.clear(); 
  lcd.print("DESTROYING<*=*>"); 
  lcd.setCursor(0,1); 
  lcd.print("F:" + String(distanceFront) + " B:" + String(distanceBack));
  //forward motion at full speed with 2 sec delay 
  fwd(); 
  speedControl(255,255); 
  delay(2000);
}


//seek Method takes in distance from front and back
void seek(long distanceFront, long distanceBack){
  //servo is rotated 180 to deceive opponents 
  turnServo(180);
  //"Seeking" is printed to LCD screen with front/back distances
  lcd.clear();
  lcd.print("SEEKING<**>"); 
  lcd.setCursor(0,1); 
  lcd.print("F:" + String(distanceFront) + " B:" + String(distanceBack)); 
  //robot is turned in intervals of 60 degrees to throughly cover 
  //the surronding area and afterwards waits for 0.5 sec 
  turnRobot(60,"cw",225,255); 
  delay(500); 
}

//avoid Method takes in the distance from the front and back 
void avoid(long distanceFront, long distanceBack){
  //lcd is cleared the "Avoiding" and the distances from front/back are printed 
  lcd.clear(); 
  lcd.print("AVOIDING<-|->"); 
  lcd.setCursor(0,1); 
  lcd.print("F:" + String(distanceFront) + " B:" + String(distanceBack));
   
  //forward motion with full speed is done for 1.25 sec  
  fwd(); 
  speedControl(255,255); 
  delay(1250); 
}

//turnServo method takes in desired angle
//and writes that to servo, and after
//delays for 0.2 sec 
void turnServo(int angle){
  myservo.write(angle);
  delay(200); 
}


//turnRobot takes in the desired angle, direction, and enable pin speeds
void turnRobot(int angle, String direction, int m1speed, int m2speed){
  
  //It takes 0.175sec to rotate 45 degrees 
  //the angle is divided by 45 and then multiplied by 175
  int rotateTime = angle/45;
  rotateTime = rotateTime*175; 
  
  //if the direction is equal to "cw"
  //clockwise motion is done with choosen speed 
  if(direction == "cw"){
    cw(); 
    speedControl(m1speed,m2speed); 
  }
  //if the direction is equal to "ccw" 
  //counterclockwise motion is done with choosen speed 
  else if(direction == "ccw"){
    ccw(); 
    speedControl(m1speed,m2speed); 
  }
  //delay of rotateTime is added afterwhich motors are stopped 
  delay(rotateTime);
  stop();
}

//speedControl for the motors 
void speedControl(int num1, int num2){
  //right wheel from the front
  analogWrite(m1spd,num1); 
  //left wheel from the front 
  analogWrite(m2spd,num2);
}

//getDistance method takes input of trig and echo
//and returns the distance gathered from the sonar 
long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH);
  long distance = duration * 0.034 / 2; 
  return distance;
}

//outOfBounds method 
boolean outOfBounds(){
  //when linesensor goes low true is returned 
  //signalling robot has stepped onto white line 
  if(digitalRead(lineSensor)==LOW){
    return true;
  }
  else{
    return false; 
  }
}

//backwards motion with motors 
void fwd(){
  digitalWrite(m1,LOW); 
  digitalWrite(m2,HIGH); 
  digitalWrite(m3,LOW); 
  digitalWrite(m4,HIGH);
}

//forward motion with motors 
void bwd(){
  digitalWrite(m1,HIGH); 
  digitalWrite(m2,LOW); 
  digitalWrite(m3,HIGH); 
  digitalWrite(m4,LOW);
}

//clockwise motion with motors
void cw(){
  digitalWrite(m1,LOW); 
  digitalWrite(m2,HIGH); 
  digitalWrite(m3,HIGH); 
  digitalWrite(m4,LOW); 
}

//counterclockwise motion with motors 
void ccw(){
  digitalWrite(m1,HIGH); 
  digitalWrite(m2,LOW); 
  digitalWrite(m3,LOW); 
  digitalWrite(m4,HIGH); 
}

//stop method turns off the motors 
void stop(){
  digitalWrite(m1,LOW); 
  digitalWrite(m2,LOW); 
  digitalWrite(m3,LOW); 
  digitalWrite(m4,LOW); 
}