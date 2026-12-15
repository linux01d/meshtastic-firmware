#if DS18B20_PIN

#include "DS18B20Sensor.h"
#include "TelemetrySensor.h"

DS18B20Sensor::DS18B20Sensor() : TelemetrySensor(meshtastic_TelemetrySensorType_DS18B20, "DS18B20") {}

void DS18B20Sensor::setup()
{
    dallas.begin();
    int n = dallas.getDS18Count();
    if (n <= 0) {
        LOG_WARN("DS18B20: no devices on GPIO %d, sensor disabled\n", DS18B20_PIN);
        return;
    }
    dallas.setResolution(DS18B20_RESOLUTION);
    LOG_DEBUG("DS18B20 setup: setResolution(%d) and wait for each measurement for %dms\n", DS18B20_RESOLUTION, dallas.millisToWaitForConversion(DS18B20_RESOLUTION));
    dallas.setWaitForConversion(true); // waiting while measuring in progress for millisToWaitForConversion(DS18B20_RESOLUTION)
    LOG_INFO("DS18B20: found %d device(s) on GPIO %d; ATTENTION: only one will be used\n", n, DS18B20_PIN);
    nodeTelemetrySensorsMap[meshtastic_TelemetrySensorType_DS18B20] = std::make_pair(n, nullptr);
    dsReady = true;
}

bool DS18B20Sensor::getMetrics(meshtastic_Telemetry *measurement)
{
    LOG_DEBUG("DS18B20 getMetrics\n");
    if (!dsReady) {
        return false;
    }

    dallas.requestTemperatures();
    float t = dallas.getTempCByIndex(0);

    if (t == DEVICE_DISCONNECTED_C) {
        LOG_WARN("DS18B20: invalid reading, sample skipped\n");
        return false;
    }

    measurement->which_variant = meshtastic_Telemetry_environment_metrics_tag;
    measurement->variant.environment_metrics.has_temperature = true;
    measurement->variant.environment_metrics.temperature = t;
    return true;
}
#endif
