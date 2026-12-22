// #include <ESP32Servo.h>

// Servo servo1;
// Servo servo2;

// const int servoPin1 = 18;
// const int servoPin2 = 19;

// int pos1 = 90;
// int pos2 = 90;

// // Mechanical zero offsets
// const int offset1 = 90;
// const int offset2 = 0;

// void moveServos(int targetPos1, int targetPos2, int delayTime) {

//     while (pos1 != targetPos1 || pos2 != targetPos2) {

//         if (pos1 < targetPos1) pos1++;
//         else if (pos1 > targetPos1) pos1--;

//         if (pos2 < targetPos2) pos2++;
//         else if (pos2 > targetPos2) pos2--;

//         servo1.write(pos1 + offset1);
//         servo2.write(pos2 + offset2);

//         delay(delayTime);
//     }
// }

// void setup() {

//     ESP32PWM::allocateTimer(0);
//     ESP32PWM::allocateTimer(1);
//     ESP32PWM::allocateTimer(2);
//     ESP32PWM::allocateTimer(3);

//     servo1.setPeriodHertz(50);
//     servo2.setPeriodHertz(50);

//     servo1.attach(servoPin1, 1000, 2000);
//     servo2.attach(servoPin2, 1000, 2000);

//     servo1.write(pos1 + offset1);
//     servo2.write(pos2 + offset2);

//     delay(1000);
// }

// void loop() {

//     moveServos(45, 45, 20);
//     delay(1000);

//     moveServos(90, 90, 20);
//     delay(1000);

//     moveServos(0, 0, 20);
//     delay(1000);
// }