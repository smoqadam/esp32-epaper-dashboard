#pragma once

#include <Arduino.h>

#include "DataModels.h"

class QuoteFetcher {
 public:
  QuoteFetcher();
  explicit QuoteFetcher(const String& endpoint);

  // Attempts to fetch a quote from the configured endpoint. Returns true on
  // success and populates outQuote; returns false and leaves outQuote
  // untouched on failure.
  bool FetchQuote(Quote& outQuote) const;

 private:
  bool ParseQuotePayload(const String& payload, Quote& outQuote) const;
  bool ExtractField(const String& payload, const char* key,
                    String& value) const;
  char DecodeEscapedChar(char escaped) const;
  bool DecodeUnicodeEscape(const String& payload, size_t& index,
                           String& value) const;

  String endpoint_;
};
