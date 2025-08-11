#include <Arduino.h>
#include "ADC_Simulation.cpp"
#include <cmath>


const float VREF = 3.3;
const float SENSITIVITY = 0.300;
const float G_CONST = 9.80665;
const float BIAS_VOLT = 2.09;

const float ANOTHER_THRESHOLD = 300;
const float THRESHOLD_HIGH = 30.0;
const float THRESHOLD_LOW = -30.0;
const float NEAR_MARGIN = 2.0;

SimADC sensor1;
SimADC2 sensor2;

int faultyAxis = -1;

const int TEST_DURATION_MS = 20000;
const int SAMPLE_INTERVAL_MS = 100;

int testSensorsAxesHealth()
{
  int sampleCount = TEST_DURATION_MS / SAMPLE_INTERVAL_MS;

  float x1[sampleCount], y1[sampleCount], z1[sampleCount];
  float x2[sampleCount], y2[sampleCount], z2[sampleCount];

  for (int i = 0; i < sampleCount; i++)
  {
    Serial.println("Initializing!");
    Accelation a1 = sensor1.read();
    Accelation a2 = sensor2.read();

    x1[i] = a1.x;
    y1[i] = a1.y;
    z1[i] = a1.z;
    x2[i] = a2.x;
    y2[i] = a2.y;
    z2[i] = a2.z;

    delay(SAMPLE_INTERVAL_MS);
  }

  auto calcRange = [sampleCount](float arr[])
  {
    float minVal = arr[0];
    float maxVal = arr[0];
    for (int i = 1; i < sampleCount; i++)
    {
      if (arr[i] < minVal) minVal = arr[i];
      if (arr[i] > maxVal) maxVal = arr[i];
    }
    return maxVal - minVal;
  };

  float ranges[6] = {
    calcRange(x1), calcRange(y1), calcRange(z1),
    calcRange(x2), calcRange(y2), calcRange(z2)
  };

  const float FAULT_THRESHOLD = 5.0;

  bool faultyAxes[6] = {false};
  int faultyCount = 0;
  int faultyIndex = -1;

  for (int i = 0; i < 6; i++)
  {
    if (ranges[i] > FAULT_THRESHOLD)
    {
      faultyAxes[i] = true;
      faultyCount++;
      faultyIndex = i;
    }
  }

  if (faultyCount > 1)
  {
    Serial.println("❌ Error: Multiple faulty axes detected!");
    while (1) delay(1000);
  }
  else if (faultyCount == 1)
  {
    Serial.print("Faulty axis detected: Sensor ");
    Serial.print((faultyIndex < 3) ? 1 : 2);
    Serial.print(" Axis ");
    Serial.println((faultyIndex % 3 == 0) ? "X" : (faultyIndex % 3 == 1) ? "Y" : "Z");
    return faultyIndex;
  }
  else
  {
    Serial.println("✅ All axes are stable.");
    return -1;
  }
}


bool nearThreshold(float val)
{
  return (val >= THRESHOLD_HIGH - NEAR_MARGIN) || (val <= THRESHOLD_LOW + NEAR_MARGIN);
}

bool checkFaultPositive(float ay2, float az2)
{
  return (ay2 * ay2 + az2 * az2) > ANOTHER_THRESHOLD;
}

int findDelay(Accelation a, Accelation b)
{
  float avrAcc = (sqrt(a.x * a.x + a.y * a.y + a.z * a.z) + sqrt(b.z * b.z + b.y * b.y)) / 2;

  if (avrAcc > 45)
  {
    return 10;
  }
  else if (avrAcc > 40)
  {
    return 20;
  }
  else if (avrAcc > 35)
  {
    return 30;
  }
  else
  {
    return 40;
  }
}

void setup()
{
  Serial.begin(115200);
  delay(2000);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  faultyAxis = testSensorsAxesHealth();

  if (faultyAxis >= 0)
  {
    Serial.print("Faulty axis index: ");
    Serial.println(faultyAxis);
  }
}

void loop()
{

  Accelation A1 = sensor1.read();
  Accelation A2 = sensor2.read();
  
  bool matchX = nearThreshold(A1.x) && checkFaultPositive(A2.y, A2.z);
  bool matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
  bool matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);

  switch (faultyAxis)
  {
  case -1: // هیچ خرابی
    matchX = nearThreshold(A1.x) && nearThreshold(A2.x);
    matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
    matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);
    break;

  case 0: // سنسور1 محور X خراب
    matchX = checkFaultPositive(A1.y, A1.z) && nearThreshold(A2.x);
    matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
    matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);
    break;
    ;

  case 1: // سنسور1 محور Y خراب
    matchX = nearThreshold(A1.x) && nearThreshold(A2.x);
    matchY = checkFaultPositive(A1.x, A1.z) && nearThreshold(A2.y);
    matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);
    break;

  case 2: // سنسور1 محور Z خراب
    matchX = nearThreshold(A1.x) && nearThreshold(A2.x);
    matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
    matchZ = checkFaultPositive(A1.y, A1.x) && nearThreshold(A2.z);
    break;

  case 3: // سنسور2 محور X خراب
    matchX = nearThreshold(A1.x) && checkFaultPositive(A2.y, A2.z);
    matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
    matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);
    break;

  case 4: // سنسور2 محور Y خراب
    matchX = nearThreshold(A1.x) && nearThreshold(A2.x);
    matchY = nearThreshold(A1.y) && checkFaultPositive(A2.x, A2.z);
    matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);
    break;

  case 5: // سنسور2 محور Z خراب
    matchX = nearThreshold(A1.x) && nearThreshold(A2.x);
    matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
    matchZ = nearThreshold(A1.z) && checkFaultPositive(A2.y, A2.x);
    break;

  default:
    matchX = nearThreshold(A1.x) && nearThreshold(A2.x);
    matchY = nearThreshold(A1.y) && nearThreshold(A2.y);
    matchZ = nearThreshold(A1.z) && nearThreshold(A2.z);
    break;
  }

  if (matchX || matchY || matchZ)
  {
    Serial.println("⚠️ Accident detect!");
    delay(findDelay(A1, A2));

    Serial.println("Opening the Airbag!");
  }

  delay(10);
}
