
#include <Arduino.h>
#include <Wire.h>

#define SERIAL_BAUD 115200

// MPU6050 I2C addresses
#define MPU1_ADDR 0x68
#define MPU2_ADDR 0x69

#define I2C_CLK_FREQ 100000

// MPU6050 registers
#define REG_WHO_AM_I 0x75
#define REG_PWR_MGMT_1 0x6B
#define REG_ACCEL_CONFIG 0x1C
#define REG_GYRO_CONFIG 0x1B
#define REG_ACCEL_XOUT_H 0x3B
#define REG_CONFIG 0x1A

// Sensor sensitivities
#define ACCEL_SENSITIVITY 16384.0
#define GYRO_SENSITIVITY 131.0

// Acceleration limit
#define ACCEL_THRESHOLD 0.50

// Accelerometer calibration offsets
float AccelOffsetX1 = 0;
float AccelOffsetY1 = 0;
float AccelOffsetZ1 = 0;

float AccelOffsetX2 = 0;
float AccelOffsetY2 = 0;
float AccelOffsetZ2 = 0;

// Gyroscope calibration settings
#define CALIBRATION_SAMPLES 2000

// Sensor 1 measurements
float AccX1, AccY1, AccZ1;
float GyroX1, GyroY1, GyroZ1;

// Sensor 2 measurements
float AccX2, AccY2, AccZ2;
float GyroX2, GyroY2, GyroZ2;

// Gyroscope calibration offsets - sensor 1
float GyroOffsetX1 = 0;
float GyroOffsetY1 = 0;
float GyroOffsetZ1 = 0;

// Gyroscope calibration offsets - sensor 2
float GyroOffsetX2 = 0;
float GyroOffsetY2 = 0;
float GyroOffsetZ2 = 0;

uint32_t startTime;


// Read 16-bit sensor value
int16_t readRawAxis() {

    int highByte = Wire.read();
    int lowByte = Wire.read();

    return (int16_t)((highByte << 8) | lowByte);
}



// Check whether an MPU6050 is connected
bool checkSensor(uint8_t address) {

    Wire.beginTransmission(address);

    if (Wire.endTransmission() != 0) {
        return false;
    }

    // Read WHO_AM_I register
    Wire.beginTransmission(address);
    Wire.write(REG_WHO_AM_I);

    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(address, (uint8_t)1) != 1) {
        return false;
    }

    uint8_t whoami = Wire.read();

    return (whoami == 0x68);
}


// Configure an MPU6050
void configureSensor(uint8_t address) {

    // Wake up MPU6050
    Wire.beginTransmission(address);
    Wire.write(REG_PWR_MGMT_1);
    Wire.write(0x00);
    Wire.endTransmission(true);

    // Set accelerometer to +/- 2g
    Wire.beginTransmission(address);
    Wire.write(REG_ACCEL_CONFIG);
    Wire.write(0x00);
    Wire.endTransmission(true);

    // Set gyroscope to +/- 250 degrees/second
    Wire.beginTransmission(address);
    Wire.write(REG_GYRO_CONFIG);
    Wire.write(0x00);
    Wire.endTransmission(true);

    // Configure digital low-pass filter
    Wire.beginTransmission(address);
    Wire.write(REG_CONFIG);
    Wire.write(0x03);
    Wire.endTransmission(true);
}


// Read all sensor measurements
bool readSensorData(
    uint8_t address,
    int16_t &rawAccX,
    int16_t &rawAccY,
    int16_t &rawAccZ,
    int16_t &rawGyroX,
    int16_t &rawGyroY,
    int16_t &rawGyroZ
) {

    Wire.beginTransmission(address);
    Wire.write(REG_ACCEL_XOUT_H);

    if (Wire.endTransmission(false) != 0) {
        return false;
    }

    if (Wire.requestFrom(address, (uint8_t)14) != 14) {
        return false;
    }

    // Accelerometer
    rawAccX = readRawAxis();
    rawAccY = readRawAxis();
    rawAccZ = readRawAxis();

    // Skip temperature
    readRawAxis();

    // Gyroscope
    rawGyroX = readRawAxis();
    rawGyroY = readRawAxis();
    rawGyroZ = readRawAxis();

    return true;
}


void checkAcceleration(float ax, float ay, float az, const char* sensorName) {
    float magnitude = sqrt(ax * ax + ay * ay + az * az);

    if (magnitude > (1.0 + ACCEL_THRESHOLD)) {
        Serial.print("WARNING: ");
        Serial.print(sensorName);
        Serial.print(" acceleration magnitude: ");
        Serial.print(magnitude, 3);
        Serial.println(" g");
    }
}


void calibrateBothSensors() {

    // Accelerometer sums
    float sumAccX1 = 0, sumAccY1 = 0, sumAccZ1 = 0;
    float sumAccX2 = 0, sumAccY2 = 0, sumAccZ2 = 0;

    // Gyroscope sums
    int32_t sumGyroX1 = 0, sumGyroY1 = 0, sumGyroZ1 = 0;
    int32_t sumGyroX2 = 0, sumGyroY2 = 0, sumGyroZ2 = 0;

    int successfulSamples1 = 0;
    int successfulSamples2 = 0;

    Serial.println();
    Serial.println("CALIBRATING BOTH MPU6050 SENSORS");
    Serial.println("Keep BOTH sensors stationary!");
    Serial.println("Keep both Z axes pointing up!");
    Serial.println("Starting in 2 seconds...");

    delay(2000);

    Serial.println("Calibration started...");

    for (int i = 0; i < CALIBRATION_SAMPLES; i++) {

        // Raw measurements for sensor 1
        int16_t ax1, ay1, az1;
        int16_t gx1, gy1, gz1;

        // Raw measurements for sensor 2
        int16_t ax2, ay2, az2;
        int16_t gx2, gy2, gz2;

        // Read sensor 1
        bool success1 = readSensorData(
            MPU1_ADDR,
            ax1, ay1, az1,
            gx1, gy1, gz1
        );

        // Read sensor 2
        bool success2 = readSensorData(
            MPU2_ADDR,
            ax2, ay2, az2,
            gx2, gy2, gz2
        );

        // Accumulate sensor 1 measurements
        if (success1) {

            sumAccX1 += ax1 / ACCEL_SENSITIVITY;
            sumAccY1 += ay1 / ACCEL_SENSITIVITY;
            sumAccZ1 += az1 / ACCEL_SENSITIVITY;

            sumGyroX1 += gx1;
            sumGyroY1 += gy1;
            sumGyroZ1 += gz1;

            successfulSamples1++;
        }

        // Accumulate sensor 2 measurements
        if (success2) {

            sumAccX2 += ax2 / ACCEL_SENSITIVITY;
            sumAccY2 += ay2 / ACCEL_SENSITIVITY;
            sumAccZ2 += az2 / ACCEL_SENSITIVITY;

            sumGyroX2 += gx2;
            sumGyroY2 += gy2;
            sumGyroZ2 += gz2;

            successfulSamples2++;
        }

        delay(3);
    }

    // Check calibration success
    if (successfulSamples1 == 0 || successfulSamples2 == 0) {
        Serial.println("ERROR: Calibration failed!");
        while (true) delay(100);
    }

    // --------------------------------
    // SENSOR 1 OFFSETS
    // --------------------------------

    AccelOffsetX1 = sumAccX1 / successfulSamples1;
    AccelOffsetY1 = sumAccY1 / successfulSamples1;
    AccelOffsetZ1 = (sumAccZ1 / successfulSamples1) - 1.0;

    GyroOffsetX1 = (float)sumGyroX1 / successfulSamples1;
    GyroOffsetY1 = (float)sumGyroY1 / successfulSamples1;
    GyroOffsetZ1 = (float)sumGyroZ1 / successfulSamples1;

    // --------------------------------
    // SENSOR 2 OFFSETS
    // --------------------------------

    AccelOffsetX2 = sumAccX2 / successfulSamples2;
    AccelOffsetY2 = sumAccY2 / successfulSamples2;
    AccelOffsetZ2 = (sumAccZ2 / successfulSamples2) - 1.0;

    GyroOffsetX2 = (float)sumGyroX2 / successfulSamples2;
    GyroOffsetY2 = (float)sumGyroY2 / successfulSamples2;
    GyroOffsetZ2 = (float)sumGyroZ2 / successfulSamples2;

    // --------------------------------
    // PRINT RESULTS
    // --------------------------------

    Serial.println();
    Serial.println("========== CALIBRATION COMPLETE ==========");

    Serial.println();
    Serial.println("MPU6050 #1");

    Serial.print("Accel X: ");
    Serial.println(AccelOffsetX1, 6);

    Serial.print("Accel Y: ");
    Serial.println(AccelOffsetY1, 6);

    Serial.print("Accel Z: ");
    Serial.println(AccelOffsetZ1, 6);

    Serial.print("Gyro X: ");
    Serial.println(GyroOffsetX1 / GYRO_SENSITIVITY, 6);

    Serial.print("Gyro Y: ");
    Serial.println(GyroOffsetY1 / GYRO_SENSITIVITY, 6);

    Serial.print("Gyro Z: ");
    Serial.println(GyroOffsetZ1 / GYRO_SENSITIVITY, 6);

    Serial.println();
    Serial.println("MPU6050 #2");

    Serial.print("Accel X: ");
    Serial.println(AccelOffsetX2, 6);

    Serial.print("Accel Y: ");
    Serial.println(AccelOffsetY2, 6);

    Serial.print("Accel Z: ");
    Serial.println(AccelOffsetZ2, 6);

    Serial.print("Gyro X: ");
    Serial.println(GyroOffsetX2 / GYRO_SENSITIVITY, 6);

    Serial.print("Gyro Y: ");
    Serial.println(GyroOffsetY2 / GYRO_SENSITIVITY, 6);

    Serial.print("Gyro Z: ");
    Serial.println(GyroOffsetZ2 / GYRO_SENSITIVITY, 6);

    Serial.println("==========================================");
}

// Setup
void setup() {

    Serial.begin(SERIAL_BAUD);

    Wire.begin(21, 22);
    Wire.setClock(I2C_CLK_FREQ);

    Serial.println();
    Serial.println("CHECKING MPU6050 CONNECTIONS");

    // Check both sensors
    bool sensor1Connected = checkSensor(MPU1_ADDR);
    bool sensor2Connected = checkSensor(MPU2_ADDR);

    Serial.print("MPU6050 #1 (0x68): ");
    Serial.println(sensor1Connected ? "CONNECTED" : "NOT FOUND");

    Serial.print("MPU6050 #2 (0x69): ");
    Serial.println(sensor2Connected ? "CONNECTED" : "NOT FOUND");

    if (!sensor1Connected || !sensor2Connected) {

        Serial.println();
        Serial.println("ERROR: Both sensors must be connected!");

        while (true) delay(100);
    }

    Serial.println();
    Serial.println("BOTH SENSORS DETECTED!");

    // Configure both sensors
    configureSensor(MPU1_ADDR);
    configureSensor(MPU2_ADDR);

    delay(100);


    // Calibrate both sensors concurrently
    calibrateBothSensors();

    // Print CSV column headers
    Serial.println(
        "Time_us,"
        "AccX1_g,AccY1_g,AccZ1_g,"
        "GyroX1_dps,GyroY1_dps,GyroZ1_dps,"
        "AccX2_g,AccY2_g,AccZ2_g,"
        "GyroX2_dps,GyroY2_dps,GyroZ2_dps"
    );

    startTime = micros();
}


// Main loop
void loop() {

    int16_t ax1, ay1, az1, gx1, gy1, gz1;
    int16_t ax2, ay2, az2, gx2, gy2, gz2;

    // Read first sensor
    bool success1 = readSensorData(
        MPU1_ADDR,
        ax1, ay1, az1,
        gx1, gy1, gz1
    );

    // Read second sensor
    bool success2 = readSensorData(
        MPU2_ADDR,
        ax2, ay2, az2,
        gx2, gy2, gz2
    );

    if (!success1 || !success2) {

        Serial.println("ERROR: Sensor reading failed!");
        return;
    }

    // --------------------------------
    // SENSOR 1: ACCELEROMETER
    // --------------------------------
    // Sensor 1
    AccX1 = (ax1 / ACCEL_SENSITIVITY) - AccelOffsetX1;
    AccY1 = (ay1 / ACCEL_SENSITIVITY) - AccelOffsetY1;
    AccZ1 = (az1 / ACCEL_SENSITIVITY) - AccelOffsetZ1;

    // Sensor 2
    AccX2 = (ax2 / ACCEL_SENSITIVITY) - AccelOffsetX2;
    AccY2 = (ay2 / ACCEL_SENSITIVITY) - AccelOffsetY2;
    AccZ2 = (az2 / ACCEL_SENSITIVITY) - AccelOffsetZ2;

    // SENSOR 1: GYROSCOPE

    GyroX1 = (gx1 - GyroOffsetX1) / GYRO_SENSITIVITY;
    GyroY1 = (gy1 - GyroOffsetY1) / GYRO_SENSITIVITY;
    GyroZ1 = (gz1 - GyroOffsetZ1) / GYRO_SENSITIVITY;

    // SENSOR 2: GYROSCOPE

    GyroX2 = (gx2 - GyroOffsetX2) / GYRO_SENSITIVITY;
    GyroY2 = (gy2 - GyroOffsetY2) / GYRO_SENSITIVITY;
    GyroZ2 = (gz2 - GyroOffsetZ2) / GYRO_SENSITIVITY;


    // Calculate elapsed time
    uint32_t timestamp = micros() - startTime;


    // --------------------------------
    // PRINT CSV DATA
    // --------------------------------

    Serial.print(timestamp);
    Serial.print(",");

    // Sensor 1
    Serial.print(AccX1, 6);
    Serial.print(",");
    Serial.print(AccY1, 6);
    Serial.print(",");
    Serial.print(AccZ1, 6);
    Serial.print(",");

    Serial.print(GyroX1, 6);
    Serial.print(",");
    Serial.print(GyroY1, 6);
    Serial.print(",");
    Serial.print(GyroZ1, 6);
    Serial.print(",");

    // Sensor 2
    Serial.print(AccX2, 6);
    Serial.print(",");
    Serial.print(AccY2, 6);
    Serial.print(",");
    Serial.print(AccZ2, 6);
    Serial.print(",");

    Serial.print(GyroX2, 6);
    Serial.print(",");
    Serial.print(GyroY2, 6);
    Serial.print(",");
    Serial.println(GyroZ2, 6);

    delay(10);
}
