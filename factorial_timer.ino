#include <TM1637Display.h>

#define DEBUG 1

// LCD connections pins:
#define CLK 2
#define DIO 3

int buzzer = 4;

// variables
unsigned long prev_time = millis();
int timer_down = -1;
int timer_up = 0;
int timer_pre = -1;
bool preshow = true;
bool up = false;

// You can set the individual segments per digit to spell words or create other symbols:
const uint8_t pr_1[] = {
  SEG_E | SEG_F | SEG_A | SEG_B | SEG_G, // P
  SEG_E | SEG_G | SEG_DP,                // r.
  SEG_DP,
  SEG_B | SEG_C                          // 1
};


// You can set the individual segments per digit to spell words or create other symbols:
const uint8_t pr_2[] = {
  SEG_E | SEG_F | SEG_A | SEG_B | SEG_G, // P
  SEG_E | SEG_G | SEG_DP,                // r.
  SEG_DP,
  SEG_A | SEG_B | SEG_G | SEG_E | SEG_D  // 2
};

// Create display object of type TM1637Display:
TM1637Display display = TM1637Display(CLK, DIO);

void setup() {
  #ifdef DEBUG
  Serial.begin(9600);
  #endif  
  display.clear();
  display.setBrightness(0);
  timer_down = 10;
  up = false;
  prev_time = millis();
  //display.setSegments(pr_2);
  timer_pre = -1;
}

void loop() {
  countdown();
  countup();
  precount();
}

void showtime(int s){ // s = seconds
  String mins_s; 
  String seconds_s;
  String out_s;
  int n; // how many numbers
  int p; // position
  
  int mins = s/60;
  int seconds = s%60;
  #ifdef DEBUG
  Serial.print(mins);
  Serial.print(":");
  Serial.println(seconds);
  #endif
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
