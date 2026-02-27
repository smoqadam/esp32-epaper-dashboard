#pragma once

#include <Arduino.h>
#include <array>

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

struct NewsArticle {
  String headline;
  String summary;
};

constexpr size_t kNewsItemCount = 3;
using NewsFeed = std::array<NewsArticle, kNewsItemCount>;
