#include <TM1637Display.h>

#define DEBUG 1

// LCD connections pins:
#define CLK 2
#define DIO 3

// variables
unsigned long prev_time = millis();
bool running = false;
int timer;

// Create display object of type TM1637Display:
TM1637Display display = TM1637Display(CLK, DIO);

void setup() {
  #ifdef DEBUG
  Serial.begin(9600);
  #endif  
  display.clear();
  display.setBrightness(0);
}

void loop() {
  countdown();
  if (! running) {
    running=true;
    timer = 90;
    prev_time = millis();
  }
}

void showtime(int s){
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
  if (out < 1000) { //if less than 10 minutes show only 3 numbers
    n = 3;
    p = 1;
  }else{
    n = 4;
    p = 0;
  }
  display.showNumberDecEx(out, 0b11100000, true, n, p);
}

void countdown() {
  unsigned long current_time = millis();
  if (running && ((current_time - prev_time >= 1000))) {  
    prev_time = millis();
    #ifdef DEBUG
    Serial.println(timer);
    #endif
    showtime(timer);
    timer -= 1;
    if (timer <= 0) {
      running = false;
      display.clear();
    }
  }
}
