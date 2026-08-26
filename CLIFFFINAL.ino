#include "lcdgfx.h"
#include "NewPing.h"
int mode = 0;
NewPing sonar(A1,A2,200);
DisplaySH1106_128x64_I2C display(-1);  // This line is suitable for most platforms by default // or (-1,{busId, addr, scl, sda, frequency})

// #define SL1 sensorDigitalRead(0, 0, 0, A1)
// #define SL2 sensorDigitalRead(0, 0, 1, A1)
int state = 0;

#define VSL1 sensorAnalogRead(0, 0, 0, A0)
#define VSL2 sensorAnalogRead(0, 0, 1, A0)
#define VSR1 sensorAnalogRead(0, 1, 0, A0)
#define VSR2 sensorAnalogRead(0, 1, 1, A0)

#define SF1 sensorDigitalRead(1, 1, 1, A0)
#define SF2 sensorDigitalRead(1, 0, 1, A0)
#define SL sensorDigitalRead(1, 0, 0, A0)
#define SR sensorDigitalRead(1, 1, 0, A0)


int Right_C_Sensor;
int Left_C_Sensor;




#define buzz 9
#define finish \
  { \
    go(0, 0); \
    while (1) \
      ; \
  }
char i;
char L=0;
char R=0;
char text[200];
char catched = 0;
char vic_recieved = 0;


void lcd_setup() {
  display.begin();
display.setFixedFont(ssd1306xled_font6x8);
  display.setFixedFont(ssd1306xled_font8x16);
  display.fill(0x00);
  display.clear();
}
void lcd_print(char x, char y, char txt[], char font_size) {
  char font_x = 0;
  char font_y = 0;
  if (font_size == 1) {
    display.setFixedFont(digital_font5x7);
    font_x = 5;
    font_y = 7;
  } else if (font_size == 2) {
    display.setFixedFont(ssd1306xled_font6x8);
    font_x = 6;
    font_y = 8;
  } else if (font_size == 3) {
    display.setFixedFont(ssd1306xled_font8x16);
    font_x = 8;
    font_y = 16;
  } else if (font_size == 4) {
    display.setFixedFont(free_calibri11x12);
    font_x = 11;
    font_y = 12;
  }

  display.printFixed(x * font_x, y * font_y, txt, STYLE_NORMAL);
}

void beep(char num) {
  for (i = 0; i < num; i++) {
    digitalWrite(9, 1);
    delay(50);
    digitalWrite(9, 0);
    delay(50);
  }
}
int sensorDigitalRead(char address_C, char address_B, char address_A, int output) {
  digitalWrite(11, address_A);
  digitalWrite(12, address_B);
  digitalWrite(13, address_C);
  delayMicroseconds(5);
  return digitalRead(output);
}
int sensorAnalogRead(char address_C, char address_B, char address_A, int output) {
  digitalWrite(11, address_A);
  digitalWrite(12, address_B);
  digitalWrite(13, address_C);
  delayMicroseconds(5);
  if(analogRead(output) > 500)
  return 2;//b
  else
  return 0;
}
void go(signed int left, signed int right) {
  
  left = -left;
  right = right;
  if (left >= 0) {
    analogWrite(3, left);
    digitalWrite(2, LOW);
  }
  else {
    analogWrite(3, left);
    digitalWrite(2, HIGH);
  }
  if (right >= 0) {
    analogWrite(5, right);
    digitalWrite(4, LOW);
  } 
  else {
    analogWrite(5, right);
    digitalWrite(4, HIGH);
  }
}

void go(double a, double b) {
  go((int) a, (int) b);
}

void test_motor() {
  digitalWrite(11, 1);
  digitalWrite(12, 1);
  digitalWrite(13, 1);
  go(255, 255);
  digitalWrite(6, 0);
  digitalWrite(7, 1);
  beep(1);
  delay(1000);


  digitalWrite(11, 1);
  digitalWrite(12, 0);
  digitalWrite(13, 1);
  go(-255, -255);
  digitalWrite(6, 1);
  digitalWrite(7, 0);
  beep(1);
  delay(1000);

  digitalWrite(11, 0);
  digitalWrite(12, 0);
  digitalWrite(13, 0);
  digitalWrite(6, 0);
  digitalWrite(7, 0);
  beep(1);
  go(0,0);
  delay(500);
}


void menu_sensor() {

  int speed=analogRead(A6)/4;
  int battery=analogRead(A7)*0.237;
  sprintf(text,"Speed=%3d  Batt=%d ",speed, battery);
  lcd_print(0,7,text,2);
}

void lcd_printSensors() {
  static int prevVSL1 = -1, prevVSL2 = -1, prevVSR1 = -1, prevVSR2 = -1;
  static int prevSF1 = -1, prevSF2 = -1, prevSL = -1, prevSR = -1;

  int vsl1 = VSL1;
  int vsl2 = VSL2;
  int vsr1 = VSR1;
  int vsr2 = VSR2;
  int sf1 = SF1;
  int sf2 = SF2;
  int sl = SL;
  int sr = SR;

  if (vsl1 != prevVSL1 || vsl2 != prevVSL2 || vsr1 != prevVSR1 || vsr2 != prevVSR2 ||
      sf1 != prevSF1 || sf2 != prevSF2 || sl != prevSL || sr != prevSR) {

    // Clear screen before reprinting updated values
    //display.clear();

    char buffer[30];

    sprintf(buffer, "VSL1: %3d", vsl1);
    lcd_print(0, 0, buffer, 2);

    sprintf(buffer, "VSL2: %3d", vsl2);
    lcd_print(0, 1, buffer, 2);

    sprintf(buffer, "VSR1: %3d", vsr1);
    lcd_print(0, 2, buffer, 2);

    sprintf(buffer, "VSR2: %3d", vsr2);
    lcd_print(0, 3, buffer, 2);

    sprintf(buffer, "SF1:%d SF2:%d", sf1, sf2);
    lcd_print(0, 5, buffer, 2);

    sprintf(buffer, "SL:%d  SR:%d", sl, sr);
    lcd_print(0, 6, buffer, 2);

    // Save current values for next comparison
    prevVSL1 = vsl1;
    prevVSL2 = vsl2;
    prevVSR1 = vsr1;
    prevVSR2 = vsr2;
    prevSF1 = sf1;
    prevSF2 = sf2;
    prevSL = sl;
    prevSR = sr;
  }
}


void setup() {
  Serial.begin(115200);
  delay(1);
  //lcd_setup();
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  pinMode(5, OUTPUT);
  pinMode(6, OUTPUT);
  pinMode(7, OUTPUT);
  pinMode(8, INPUT_PULLUP);
  pinMode(9, OUTPUT);
  pinMode(10, INPUT_PULLUP);
  pinMode(11, OUTPUT);
  pinMode(12, OUTPUT);
  pinMode(13, OUTPUT);
  beep(1);
  delay(5000);
}

const double MSPD=500;//THIS IS IMPORTANT
void loop() {  //CHANGE THE DELAY BACK TO 1000 FOR THE SPIN//CHANGE THE DELAY BACK TO 1000 FOR THE SPIN
//CHANGE THE DELAY BACK TO 1000 FOR THE SPIN/CHANGE THE DELAY BACK TO 1000 FOR THE SPIN/CHANGE THE DELAY BACK TO 1000 FOR THE SPIN
  if (VSL1 == 0 && VSR1 == 0 && SF1==0 && SF2==0){// all white
    delay(100);
    while(VSL1 == 0 && VSR1 == 0 ){

      go(-MSPD*0.8,-MSPD*0.8);
    }
    go(-MSPD*0.8,-MSPD*0.8);
    delay(1000);
  }
  
  else if (VSL1 == 2 && VSR1 == 0 && SF1==0 && SF2==0){//right white
    delay(100);
    go(-MSPD*0.4,-MSPD*0.6); 
    delay(500);
    // go(MSPD*0.5,-MSPD*0.5);
    // delay(300);
 }
  else if (VSL1 == 0 && VSR1 == 2 && SF1==0 && SF2==0){// left white
    delay(100);
    go(-MSPD*0.7,-MSPD*0.4);
    delay(500);
    go(MSPD*0.5,-MSPD*0.5);
    delay(400);
    }

  else if (VSL1 == 0 && VSR1 == 0 && (SF1==1 || SF2==1)){//front pole
    delay(100);
    go(-MSPD*0.6,-MSPD*0.6);
    delay(400);
    go(-MSPD*0.6,MSPD*0.6);
    delay(300);
  }
  
  else if (VSL1 == 0 && VSR1 == 2 && (SF1==1 || SF2==1)){//left white pole
    delay(100);
    go(-MSPD*0.7,-MSPD*0.5);
    delay(400);
    go(-MSPD*0.6,MSPD*0.6);
    delay(500);
  }

  else if (VSL1 == 2 && VSR1 == 0 && (SF1==1 || SF2==1)){//right white pole
    delay(100);
    go(-MSPD*0.6,-MSPD*0.7);
    delay(500);
    go(-MSPD*0.5,MSPD*0.5);
    delay(300);
  }

  else if (VSL1 == 2 && VSR1 == 2 && (SF1==1 || SF2==1)){//object detected
    go(MSPD,MSPD);
  }
  else{
    go(MSPD,MSPD*0.85);
  }

}
