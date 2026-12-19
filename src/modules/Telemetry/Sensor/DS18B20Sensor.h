// DS18B20Sensor.h
#pragma once
#include "TelemetrySensor.h"
#include <OneWire.h>
#include <DallasTemperature.h>

#ifndef DS18B20_PIN
#define DS18B20_PIN 45
#endif
#ifndef DS18B20_RESOLUTION
#define DS18B20_RESOLUTION 9
#endif

class DS18B20Sensor : public TelemetrySensor
{
  public:
    DS18B20Sensor();
    ~DS18B20Sensor() override = default;

    void setup() override;
    bool getMetrics(meshtastic_Telemetry *measurement) override;

  private:
    OneWire oneWire = OneWire(DS18B20_PIN);
    DallasTemperature dallas = DallasTemperature(&oneWire);
    bool dsReady = false;
};
