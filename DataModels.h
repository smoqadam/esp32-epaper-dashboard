#pragma once

#include <Arduino.h>

struct WeatherInfo {
  String location;
  String description;
  String updatedAt;
  uint16_t conditionCode;
  float temperatureC;
  float feelsLikeC;
  uint8_t humidity;
  float windKph;
};

struct Quote {
  String text;
  String author;
};
