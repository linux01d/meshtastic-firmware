<div align="center" markdown="1">

<img src=".github/meshtastic_logo.png" alt="Meshtastic Logo" width="80"/>
<h1>Fork of original Meshtastic Firmware with DS18B20 temperature sensor support</h1>


[Original Meshtastic Firmware README.md here](README_original.md)
</div>

## Precautions
  
  1. You must use 4.7kOhm pullup resistor between 3.3v and data contacts of DS18B20, be careful.
  1. Only one thermal sensor per node supported because telemetry packet serialized via protobuf has only one field for thermal value. You can connect up to 8 sensors, but in telemetry will be used just first one.
  1. Sensor resolution with 9 bits gives 0.5 degrees accuracy in cost of 94ms waiting in measuring, this is default in build settings. Look DallasTemperature::millisToWaitForConversion() for details. Higher values not recommended cause method getMetrics blocks whole firmware processing on this period. Parameter `-D DS18B20_RESOLUTION=##` used for that.
  1. Default GPIO pin 45 is used for DS18B20, but you can choose another one in platformio.ini file changing parameter `-D DS18B20_PIN=45` according your board.
  1. Only Heltec v3 and v4 tested at proof-of-concept moment, but you can create another profiles at `variants/esp32s3` directory.
  1. This fork based on `v2.7.26.54e0d8d` release and there are no another versions in support.
  1. You must enable telemetry module in node settings to see values from DS18B20 sent to mesh with `telemetry.environment_update_interval` in seconds.
  1. This custom firmware making impossble OTA firmware updates from mainstream.

## Build and burn into the board
### Prepare
  * Prepare your build environment (link to original Meshtastic Firmware README.md above)
### Choose your variant and run command in PlatformIO Core CLI:
  * `pio run -e heltec-v3-ds18b20 -t upload`
  * `pio run -e heltec-v4-ds18b20 -t upload` 