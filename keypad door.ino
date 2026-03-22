#include <Keypad.h>
#include <Servo.h>

Servo lockServo;

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
{'1','2','3','A'},
{'4','5','6','B'},
{'7','8','9','C'},
{'*','0','#','D'}
};

byte rowPins[ROWS] = {9,8,7,6};
byte colPins[COLS] = {5,4,3,2};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

String password = "1234";
String input = "";

int buzzer = 11;

void setup(){
  Serial.begin(9600);
  lockServo.attach(10);
  lockServo.write(0);

  pinMode(buzzer, OUTPUT);
}

void loop(){

  char key = keypad.getKey();

  if(key){

    Serial.println(key);

    if(key == '*'){ 
      input = "";
      Serial.println("Clear");
    }

    else if(key == '#'){ 

      if(input == password){

        Serial.println("Access Granted");

        lockServo.write(90);
        delay(3000);
        lockServo.write(0);

      }
      else{

        Serial.println("Wrong Password");

        tone(buzzer,1000);
        delay(1000);
        noTone(buzzer);

      }

      input="";
    }

    else{

      input += key;
      Serial.println(input);

    }

  }
}