#include <Arduino.h>
#include "esp_dsp.h"

constexpr uint32_t ARRAY_SIZE = 10000;
float arrayA[ARRAY_SIZE];
float arrayB[ARRAY_SIZE];

void setup()
{
    Serial.begin(115200);
    delay(2000);

    // Populate arrays with random floating-point numbers
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        arrayA[i] = random(1, 100) / 10.0f;
        arrayB[i] = random(1, 100) / 10.0f;
    }

    Serial.println("--- ESP32-S3 Vector Instruction (SIMD) Test ---");
    Serial.printf("Calculating Dot Product for %d elements...\n\n", ARRAY_SIZE);

    // 1. Standard CPU Calculation (Scalar)
    float resultCPU = 0;
    unsigned long startCPU = micros();
    
    for (int i = 0; i < ARRAY_SIZE; i++)
    {
        resultCPU += arrayA[i] * arrayB[i];
    }
    
    unsigned long endCPU = micros();

    // 2. AI Accelerated Calculation (SIMD Vector Instructions)
    float resultSIMD = 0;
    unsigned long startSIMD = micros();
    
    // This ESP-DSP function forces the S3 to use its hardware vector instructions
    dsps_dotprod_f32(arrayA, arrayB, &resultSIMD, ARRAY_SIZE);
    
    unsigned long endSIMD = micros();

    // --- Print Benchmark Results ---
    Serial.println("--- Results ---");
    Serial.print("CPU Result:  "); 
    Serial.println(resultCPU);
    Serial.print("CPU Time:    "); 
    Serial.print(endCPU - startCPU); 
    Serial.println(" microseconds\n");
    
    Serial.print("SIMD Result: "); 
    Serial.println(resultSIMD);
    Serial.print("SIMD Time:   "); 
    Serial.print(endSIMD - startSIMD); 
    Serial.println(" microseconds");
}

void loop()
{
    // Benchmark is complete; do nothing
}
