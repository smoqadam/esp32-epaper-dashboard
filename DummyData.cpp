#include "DummyData.h"

namespace DummyData {

WeatherInfo GetWeather() {
  WeatherInfo info;
  info.location = "Lakeview";
  info.description = "Rainy";
  info.updatedAt = "08:05";
  info.conditionCode = 7;  // Sample: light rain
  info.temperatureC = 21.4F;
  info.feelsLikeC = 22.0F;
  info.humidity = 58;
  info.windKph = 14.7F;
  return info;
}

NewsFeed GetNews() {
  return NewsFeed{{
      {"City launches bike lanes",
       "New protected lanes connect north and south."},
      {"Tech meetup tonight",
       "Makers share sensor projects at the community lab."},
      {"Weekend farmers market",
       "Seasonal fruit and live music return downtown."},
  }};
}

Quote GetQuote() {
  Quote quote;
  quote.text =
      "Be yourself; everyone else is already taken.";
  quote.author = "Oscar Wilde";
  return quote;
}

}  // namespace DummyData
