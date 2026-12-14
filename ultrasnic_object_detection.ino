#include<Wire.h>
#include<hd44780.h>
#include<hd44780ioClass/hd44780_I2Cexp.h>


#define TRIG_PIN 12
#define ECHO_PIN 11
#define BUZZER_PIN 6
#define LED_PIN 13
#define ALERT_DISTANCE_CM 20

hd44780_I2Cexp lcd;

void setup() {
  
  pinMode(TRIG_PIN,OUTPUT);
  pinMode(ECHO_PIN,INPUT);
  pinMode(BUZZER_PIN,OUTPUT);
  pinMode(LED_PIN,OUTPUT);

  lcd.begin(16,2);
  lcd.backlight();

  lcd.setCursor(0,0);
  lcd.print("Distance");
  lcd.setCursor(0,1);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

float readDistance()
{
  digitalWrite(TRIG_PIN,LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN,HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN,LOW);

  long duration = pulseIn(ECHO_PIN,HIGH,70000);

  float distance = duration*0.034/2;

  if((distance >= 1) && (distance <= 90))
  {
    return distance;
  }else
  {
    return -1;
  }
}

void loop()
 {
  float distance = -1;
   
   for(int i = 0; i < 3; i++)
   {
    distance = readDistance();

    if(distance != -1)
    {
      break;
    }
   }

   lcd.clear();

   if(distance != -1)
   {
    lcd.setCursor(0,0);
    lcd.print("Distance: ");
    lcd.setCursor(0,1);
    lcd.print(distance,1);
    lcd.print(" cm");

    if(distance <= ALERT_DISTANCE_CM)
    {
      digitalWrite(LED_PIN,HIGH);
      digitalWrite(BUZZER_PIN,HIGH);
    }
   
    else{
      digitalWrite(LED_PIN,LOW);
      digitalWrite(BUZZER_PIN,LOW);
    }
   }
    else
    {

      lcd.setCursor(0,0);
      lcd.print("No Object");
      lcd.setCursor(0,1);
      lcd.print("Detected");

      digitalWrite(LED_PIN,LOW);
      digitalWrite(BUZZER_PIN,LOW);
    }

    delay(500);
   

}
