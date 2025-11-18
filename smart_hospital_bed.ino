#include <LiquidCrystal.h>
#include <Ultrasonic.h>
#include <SoftwareSerial.h>
#include <dht.h>
/*************smart bed project*************/
/*const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;*/
/*LiquidCrystal lcd(rs, en, d4, d5, d6, d7);*/
//yellow wire for motor is connected to pin 6 
//blue wire ............................ pin 7
// orange wire for trig is pin 9
//grey wire for echo is pin 10
/* defining part and intislisation*/
char rx = 0 ; 
char tx = 1 ;
char trig =9;
char echo = 8; 
char ThermistorPin = 0;
char tilt_pin = 2 ;
char blue_led = 10 ;
char green_led = 13 ; 
char motor_pin_1 = 6 ;
char motor_pin_2 = 7 ;
int DHT11_PIN = 11 ;

int Vo;
float R1 = 10000;
float lnR2, T, Tc;
float A = 0.001125308852122, B = 0.000234711863267, C = 0.000000085663516;
float distance ;
char tilt_status ;
char Bed_humidiy_status;
int precense_status;
Ultrasonic ultrasonic(trig,echo); 
SoftwareSerial bluetooth(rx, tx); //RX, TX
dht DHT;
/*---------------------------*/


void setup() {
Serial.begin(9600);
/*lcd.begin(16, 2);*/
/*lcd.print("Tempreture:");*/
pinMode(tilt_pin,INPUT);//tilt sensor pin
pinMode(blue_led,OUTPUT);//LED pin blue
pinMode(green_led,OUTPUT);//LED pin green
pinMode(A2,INPUT);//piezo sensor pin
pinMode(trig,OUTPUT);//triger pin for ultrasonic sensor
pinMode(echo,INPUT);
pinMode(motor_pin_1,OUTPUT);//motor pin 1
pinMode(motor_pin_2,OUTPUT);//motor pin 2 
bluetooth.begin(9600);



}

void loop() {
float piezoread = analogRead(A2);
int chk = DHT.read11(DHT11_PIN);

  Vo = analogRead(ThermistorPin);//to read voltage from resistor
  lnR2 = log(R1 * ((1023.0 / (float)Vo) - 1.0)); //1023 is the corresponding value of 5 volt we can also map it if we want  
  T = (1.0 / (A + B*lnR2 + C*lnR2*lnR2*lnR2));//equation to get temprature (steinhart and hart equation)
  Tc = T - 273.15;//toconvert tempreture form kelvin to celisuis
  
    /*lcd.setCursor(0, 1);
 lcd.print(Tc );
 lcd.setCursor(6,2);
 lcd.print("C" );*/

  if(DHT.temperature>37){//condition to see if some one sitting in bed
    digitalWrite(blue_led,1);
    precense_status = 1;
    //bluetooth.print(precense_status); 
    
    }
    else{
          digitalWrite(blue_led,0);
          precense_status = 0;
      //    bluetooth.print(precense_status);

      }
    if(digitalRead(2) == 1){//to see if bed is tilted or not
          digitalWrite(green_led,1);
          tilt_status = 1;
       //   bluetooth.print(tilt_status);  
            delay(500);
          digitalWrite(green_led,0);
             
      }else{
        tilt_status = 0;
        digitalWrite(green_led,0);

     //   bluetooth.print(tilt_status); 
        }
   if( piezoread > 100){// condition to see if someone present on bed
        /*lcd.setCursor(9, 1);
        lcd.print("Abss");
        delay(5);*/
    }
    else{
  /*lcd.setCursor(9, 1);
       
       lcd.print("Press");
delay(5);*/
      
}
if(DHT.humidity > 60){
   Bed_humidiy_status = 1;
   
   //bluetooth.print(Bed_humidiy_status); 

  }else{
   Bed_humidiy_status = 0;
 //  bluetooth.print(Bed_humidiy_status);}
  }
  if(distance < 5){
  digitalWrite(motor_pin_1,1);
  digitalWrite(motor_pin_2,0);
  
  } else{
    digitalWrite(motor_pin_1,0);
    digitalWrite(motor_pin_2,0);
    }
   

     distance= ultrasonic.read();
     /*Serial.println(distance);*/
   /* Serial.println("\n");
     Serial.println(tilt_status);
     Serial.println("\n");
     Serial.println(Bed_humidiy_status);*/
     /*Serial.println("\n");
     Serial.println(precense_status);
     Serial.println("\n");
     Serial.println(DHT.temperature);
     Serial.println("\n");
     Serial.println(DHT.humidity);
     Serial.println("\n");
     Serial.println(distance);*/
     if(!precense_status){
        Serial.print("patient is absent");
        Serial.print("\n");
        }
      if(tilt_status){
        Serial.print("bed is tilted");
        Serial.print("\n");
        }
       if(Bed_humidiy_status){
        Serial.print("bed is wet");
        Serial.print("\n");}
     
     delay(1000);


     



}
