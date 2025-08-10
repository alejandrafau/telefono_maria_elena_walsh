#include "Arduino.h"  // Incluye la biblioteca base de Arduino.
#include "DFRobotDFPlayerMini.h"
#include <SoftwareSerial.h>  // Incluye la biblioteca para crear puertos seriales software.


bool cerca = false;
bool sonando = false;
int cancion = 1;
int LDR = A0;
int umbral = 120;
SoftwareSerial mySerial(5,4); // RX, TX
DFRobotDFPlayerMini myDFPlayer;
void reproduccionCanciones(bool cerca);
int elegirCancion();


void setup() {
    Serial.begin(9600); 
    mySerial.begin(9600);
    Serial.println("Com ser inicializada");
    if (!myDFPlayer.begin(mySerial)) {
     Serial.println(F("No se pudo inicializar DFPlayer:"));
     while(true);
  }
    //myDFPlayer.begin(mySerial);
    //delay(2000);  // Espera 2 segundos para que el módulo esté listo.
    Serial.println("Modulo inicializado");
    myDFPlayer.volume(15);  // Establece el volumen a 20.
    myDFPlayer.EQ(DFPLAYER_EQ_NORMAL);  // Establece el ecualizador a normal.
    myDFPlayer.outputDevice(DFPLAYER_DEVICE_SD);  // Selecciona la tarjeta SD como dispositivo de salida.

}

void loop() {
 int lecturaLDR= analogRead(LDR);
  Serial.println(lecturaLDR);

if (lecturaLDR < umbral){
  cerca = true;
  //Serial.println("Persona cerca");   
}
else{
 cerca = false;
 //Serial.println("Persona lejos");
  }

reproduccionCanciones(cerca);


}

void reproduccionCanciones(bool cerca) {
    if (cerca && !sonando) {
        myDFPlayer.play(cancion);
        sonando = true;
    } else if (!cerca && sonando) {
        myDFPlayer.stop();
        sonando = false;
    }else if (!cerca && !sonando){
      cancion = elegirCancion();
    }
    delay(800);
}

int elegirCancion(){
  if (cancion < 11){
    cancion++;
  }
  else{
    cancion = 0;
  }
  return cancion;
  
}
