#include <TM1637Display.h>

#define DEBUG 1

// LCD connections pins:
#define CLK 2
#define DIO 3

// variables
unsigned long start_time = millis();
bool running = false;
int timer_time;

// Create display object of type TM1637Display:
TM1637Display display = TM1637Display(CLK, DIO);

void setup() {
  #ifdef DEBUG
  Serial.begin(9600);
  #endif  
  display.clear();
  display.setBrightness(0);
  running = true;
  timer_time = 90;
  start_time = millis();
}

void loop() {
  countdown();
}

void showtime(int s){
  int mins = s/60;
  int seconds = s%60;
  int n;
  int p;
  #ifdef DEBUG
  Serial.print(mins);
  Serial.print(":");
  Serial.println(seconds);
  #endif
  String mins_s;
  String seconds_s;
  String out_s;
  if (seconds < 10) {
    seconds_s = "0";
  }
  mins_s = String(mins);
  seconds_s.concat(String(seconds));
  out_s = mins_s+seconds_s;
  #ifdef DEBUG
  Serial.println(out_s);
  #endif
  int out;
  out = out_s.toInt();
  //display.showNumberDec(out);
  if (out < 1000) {
    n = 3;
    p = 1;
  }else{
    n = 4;
    p = 0;
  }
  display.showNumberDecEx(out, 0b11100000, false, n, p);
}

void countdown() {
  unsigned long current_time = millis();
  if (running && ((current_time - start_time >= 1000))) {  
    start_time = millis();
    #ifdef DEBUG
    Serial.println(timer_time);
    #endif
    //display.showNumberDec(timer_time);
    showtime(timer_time);
    timer_time -= 1;
    if (timer_time <= 0) {
      running = false;
      display.clear();
      //timer_time=1000;
      //running=true;
    }
  }
}
