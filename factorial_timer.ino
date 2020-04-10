#include <TM1637Display.h>
#include "SR04.h"

#define DEBUG 1

// connections pins:
#define CLK 2
#define DIO 3
#define buzzer 8
#define TRIG_PIN 7
#define ECHO_PIN 6

// variables
unsigned long prev_time = millis();
int timer_down = -1;
int timer_up = 0;
int timer_pre = -1;
bool preshow = true;
bool up = false;
unsigned long last_read = millis();
float factor = 10;
int mode = -1;

const uint8_t pr_1[] = {
  SEG_E | SEG_F | SEG_A | SEG_B | SEG_G, // P
  SEG_E | SEG_G | SEG_DP,                // r.
  SEG_DP,
  SEG_B | SEG_C                          // 1
};


const uint8_t pr_2[] = {
  SEG_E | SEG_F | SEG_A | SEG_B | SEG_G, // P
  SEG_E | SEG_G | SEG_DP,                // r.
  SEG_DP,
  SEG_A | SEG_B | SEG_G | SEG_E | SEG_D  // 2
};

const uint8_t pr_3[] = {
  SEG_E | SEG_F | SEG_A | SEG_B | SEG_G, // P
  SEG_E | SEG_G | SEG_DP,                // r.
  SEG_DP,
  SEG_A | SEG_B | SEG_C | SEG_D | SEG_G  // 3
};

// Create display object of type TM1637Display:
TM1637Display display = TM1637Display(CLK, DIO);

// Ultrasonic sensor
SR04 sr04 = SR04(ECHO_PIN,TRIG_PIN);
long dist;
int min_dist = 50;

void setup() {
  #ifdef DEBUG
  Serial.begin(9600);
  #endif  
  display.clear();
  display.setBrightness(0);
  prev_time = millis();
}

void loop() {
  read_sensor();
  //mode_config();
  countdown();
  countup();
  precount();
}

void read_sensor () {
  if ((millis() - last_read) > 1000) { // debounce
    dist=sr04.Distance(); 
    if (dist <= min_dist) {
      #ifdef DEBUG 
      Serial.print(dist);
      Serial.println(" cm");  
      #endif 
      if (mode < 3) {
        mode++;
        #ifdef DEBUG 
        Serial.print("mode: ");
        Serial.println(mode);  
        #endif 
        last_read = millis();
      }else{
        mode = -1;
        #ifdef DEBUG 
        Serial.print("mode: ");
        Serial.println(mode);  
        #endif 
        last_read = millis();
      }
      set_mode();
    }
  }
}

void set_mode() {
  switch(mode){
        case -1:
        {
          display.clear();
          timer_pre = -1;
          timer_down = -1;
          up = false;
          break;
        }
        case 0:
        {
          #ifdef DEBUG 
          Serial.println("0");  
          #endif  
          display.setSegments(pr_1);
          delay(1000);
          display.clear();
          preshow = true;
          timer_pre = 5;
          timer_up = 0;
          timer_down = -1;
          up = true;
          break;
        }
        case 1:
        { 
          #ifdef DEBUG
          Serial.println("1"); 
          #endif 
          if (up) {
            tone(buzzer, 1319, 25);
            timer_down = (timer_up-1)*factor;
            up = false;
          }
          break;
        }
        case 2: 
        {
          #ifdef DEBUG
          Serial.println("2");
          #endif  
          display.setSegments(pr_2);
          delay(1000);
          display.clear();
          timer_pre = 5;
          timer_down = -1;
          up = false; 
          break;
        }
        case 3: 
        {
          #ifdef DEBUG
          Serial.println("3"); 
          #endif 
          display.setSegments(pr_3);
          delay(1000);
          display.clear(); 
          timer_pre = 5;
          timer_down = -1;
          up = false;  
          break;
        }
  }
}

void showtime(int s){ // s = seconds
  String mins_s; 
  String seconds_s;
  String out_s;
  int n; // how many numbers
  int p; // position
  
  int mins = s/60;
  int seconds = s%60;
  //#ifdef DEBUG
  //Serial.print(mins);
  //Serial.print(":");
  //Serial.println(seconds);
  //#endif
  if (seconds < 10) { 
    seconds_s = "0"; //seconds zero padding
  }
  mins_s = String(mins); //minutes as string
  seconds_s.concat(String(seconds)); //seconds as string
  out_s = mins_s+seconds_s; //output as string
  int out;
  out = out_s.toInt();
  if (out < 1000) { // if less than 10 minutes show only 3 numbers
    n = 3;
    p = 1;
  }else{ // else show 4 numbers
    n = 4;
    p = 0;
  }
  display.showNumberDecEx(out, 0b11100000, true, n, p);
}

void countdown() {
  if (timer_down < 0) {
    return;
  }
  unsigned long current_time = millis();
  if (current_time - prev_time >= 1000) {  
    prev_time = millis();
    #ifdef DEBUG
    Serial.println(timer_down);
    #endif
    showtime(timer_down);
    timer_down--;
    if (timer_down < 0) {
      tone(buzzer, 1760, 250);
    }
  }
}

void precount(){
  if (timer_pre < 0) {
    return;
  }  
  unsigned long current_time = millis();
  if (current_time - prev_time >= 500) {
    prev_time = millis();
    #ifdef DEBUG
    Serial.println(timer_pre);
    #endif
    if (preshow) {
      showtime(timer_pre);
      if (timer_pre > 0) {
        tone(buzzer, 1319, 50);
      }else{
        tone(buzzer, 1760, 250);
        switch (mode){
          case 0:
          {
            up = true;
            timer_up = 0;
            timer_down = -1;
            break;
          }
          case 2:
          {
            up = false;
            timer_down = 60;
            break;
          }
          case 3:
          {
            up = false;
            timer_down = 180;
            break;
          }
        }
      }
      preshow = false;
      timer_pre--;
    }else{
      display.clear();
      preshow=true;
    }
  }
}

void countup(){
  unsigned long current_time = millis();
  if ((up) & (current_time - prev_time >= 1000)) {
    prev_time = millis();
    #ifdef DEBUG
    Serial.println(timer_up);
    #endif
    showtime(timer_up);
    timer_up++;
  }
}
