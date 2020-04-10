#include <TM1637Display.h>
#include <IRremote.h>

#define DEBUG 1

// connections pins:
#define CLK 2
#define DIO 3
#define buzzer 8
#define RECV_PIN 7

// variables
unsigned long prev_time = millis();
int timer_down = -1;
int timer_up = 0;
int timer_pre = -1;
bool preshow = true;
bool up = false;
unsigned long last_read = millis();
float factor = 10;
char mode = -1;
bool down = false;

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

// IR receiver
IRrecv irrecv(RECV_PIN);

decode_results results;

void setup() {
  #ifdef DEBUG
  Serial.begin(9600);
  #endif  
  irrecv.enableIRIn(); // Start the receiver
  display.clear();
  display.setBrightness(0);
  prev_time = millis();
}

void loop() {
  read_receiver();
  mode_config();
  countdown();
  countup();
  precount();
}

void mode_config() {
  switch (mode){
    case 0:
    {
      if (timer_pre <= 0) {
        up = true;
      }
      break;
    }
    case 2:
    {
      if ((down)) {
        timer_down = 60;
      }
      break;
    }
    case 3:
    {
      if ((down)){
        timer_down = 180;
      }
      break;
    }
  }
}

void read_receiver () {
  if ((millis() - last_read) > 100) { // debounce
    if (irrecv.decode(&results)) {
      switch(results.value){
        case 0xFF6897:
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
          mode = 0;
          break;
        }
        case 0xFF30CF:
        { 
          #ifdef DEBUG
          Serial.println("1"); 
          #endif 
          if (up) {
            tone(buzzer, 1319, 25);
            timer_down = (timer_up-1)*factor;
            up = false;
            mode = 1;
          }
          break;
        }
        case 0xFF18E7: 
        {
          #ifdef DEBUG
          Serial.println("2");
          #endif  
          display.setSegments(pr_2);
          delay(1000);
          display.clear();
          timer_pre = 5;
          timer_down = -1;
          mode = 2;
          up = false;  
          break;
        }
        case 0xFF7A85: 
        {
          #ifdef DEBUG
          Serial.println("3"); 
          #endif 
          display.setSegments(pr_3);
          delay(1000);
          display.clear(); 
          timer_pre = 5;
          timer_down = -1;
          mode = 3;
          up = false;  
          break;
        }
        case 0xFFE21D:
        {
          #ifdef DEBUG
          Serial.println("Stop"); 
          #endif 
          display.clear();
          tone(buzzer, 1319, 25);
          timer_pre = -1;
          timer_down = -1;
          mode = -1;
          up = false;
          break;
        }
        #ifdef DEBUG
        default:
        {
          Serial.println(results.value,HEX);
        }
        #endif
      }
      last_read = millis();
      irrecv.resume(); // Receive the next value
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
  down=false;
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
        down=true;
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
