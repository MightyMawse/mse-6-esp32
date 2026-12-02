#include "shared.h"
#include "imu.h"
#include "ultrasonic.h"
#include "utils.h"
#include "motor.h"

//REMOVE LATER
#include "sound.h" 
#include "viola.h"
#include "AudioFileSourcePROGMEM.h"
#include "AudioGeneratorWAV.h"
#include "AudioOutputI2SNoDAC.h" 

AudioGeneratorWAV *wav;
AudioFileSourcePROGMEM *file;
AudioOutputI2SNoDAC *out;

UltraSonic* pUltra;
IMU* pIMU;
Motor* pMotor1;
Motor* pMotor2;

String accelerationLabels[3] = {"X", "Y", "Z"};
String* pLabels;

float distance = 0;
actuator_event event;

void startupMessage();

void setup() {
  Serial.begin(9600);
  delay(2000);
  startupMessage();

  pLabels = accelerationLabels;
  
  event.throttle = THROTTLE_HALF;
  event.direction = REVERSE;

  //pUltra = new UltraSonic();
  //pIMU = new IMU();
  //pMotor1 = new Motor("Motor1"); 
  //pMotor1->setEnPin(23);
  //pMotor1->setInPin(16, 17);

  //pMotor2 = new Motor("Motor2");
  //pMotor2->setEnPin(22);
  //pMotor2->setInPin(18, 5);

  Serial.printf("WAV start\n");

  audioLogger = &Serial;
  file = new AudioFileSourcePROGMEM(viola, sizeof(viola));
  out = new AudioOutputI2SNoDAC();
  out->SetPinout(26, 25, 22); // BCLK, LRC, DOUT
  //out->SetGain(0.1);
  //out->SetBuffers(8, 256);
  wav = new AudioGeneratorWAV();
  wav->begin(file, out);
}

void loop() {
  // Ultrasonic
  /*
  distance = pUltra->read();
  if(distance > 0){
    Serial.println(pUltra->getName() + ' ' + distance);
  }
  */

  // IMU
  //pIMU->read();
  //Serial.println(util_vecToString(pIMU->getAcceleration(), pLabels));
  //delay(500);

  // Motor
  //pMotor1->actuate(event);
  //pMotor2->actuate(event);

  //Speaker (Move later)
  if (wav->isRunning()) {
    if (!wav->loop()) {
      wav->stop();
    }
  } else {
    Serial.printf("WAV done\n");
    delay(1000);
  }
}

void startupMessage(){
  Serial.println("========================================");
  Serial.println("  MSE-6 SERIES REPAIR DROID");
  Serial.println("  Property of Mason McInerney @ Exponential Labs");
  Serial.println("========================================");
}