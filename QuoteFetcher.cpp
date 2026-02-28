#include "QuoteFetcher.h"

#include <HTTPClient.h>
#include <WiFiClientSecure.h>

namespace {
constexpr const char* kDefaultQuoteEndpoint =
    "https://zenquotes.io/api/random/kasjbdfsadhfkjshdfsadf";
constexpr uint16_t kRequestTimeoutMs = 6000;

int HexDigitToInt(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'a' && c <= 'f') {
    return 10 + (c - 'a');
  }
  if (c >= 'A' && c <= 'F') {
    return 10 + (c - 'A');
  }
  return -1;
}
}  // namespace

QuoteFetcher::QuoteFetcher() : endpoint_(kDefaultQuoteEndpoint) {}

QuoteFetcher::QuoteFetcher(const String& endpoint) : endpoint_(endpoint) {
  if (endpoint_.isEmpty()) {
    endpoint_ = kDefaultQuoteEndpoint;
  }
}

bool QuoteFetcher::FetchQuote(Quote& outQuote) const {
  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setTimeout(kRequestTimeoutMs);
  if (!http.begin(client, endpoint_)) {
    Serial.println("[QuoteFetcher] Failed to start HTTP connection");
    return false;
  }

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.printf("[QuoteFetcher] HTTP error: %d\n", httpCode);
    http.end();
    return false;
  }

  const String payload = http.getString();
  http.end();
  if (payload.isEmpty()) {
    Serial.println("[QuoteFetcher] Empty payload");
    return false;
  }
  return ParseQuotePayload(payload, outQuote);
}

bool QuoteFetcher::ParseQuotePayload(const String& payload,
                                     Quote& outQuote) const {
  String text;
  String author;
  if (!ExtractField(payload, "q", text)) {
    Serial.println("[QuoteFetcher] Missing quote text");
    return false;
  }
  if (!ExtractField(payload, "a", author)) {
    Serial.println("[QuoteFetcher] Missing quote author");
    return false;
  }
  outQuote.text = text;
  outQuote.author = author;
  return true;
}

bool QuoteFetcher::ExtractField(const String& payload, const char* key,
                                String& value) const {
  const String pattern = "\"" + String(key) + "\":\"";
  int start = payload.indexOf(pattern);
  if (start < 0) {
    return false;
  }
  start += pattern.length();
  value = "";
  value.reserve(64);

  const size_t length = payload.length();
  bool escape = false;
  for (size_t i = start; i < length; ++i) {
    const char c = payload[i];
    if (escape) {
      if (c == 'u') {
        if (!DecodeUnicodeEscape(payload, i, value)) {
          return false;
        }
      } else {
        value += DecodeEscapedChar(c);
      }
      escape = false;
      continue;
    }

    if (c == '\\') {
      escape = true;
      continue;
    }
    if (c == '"') {
      return true;
    }
    value += c;
  }
  return false;
}

char QuoteFetcher::DecodeEscapedChar(char escaped) const {
  switch (escaped) {
    case '"':
    case '\\':
    case '/':
      return escaped;
    case 'b':
      return '\b';
    case 'f':
      return '\f';
    case 'n':
      return '\n';
    case 'r':
      return '\r';
    case 't':
      return '\t';
    default:
      return escaped;
  }
}

bool QuoteFetcher::DecodeUnicodeEscape(const String& payload, size_t& index,
                                       String& value) const {
  if (index + 4 >= payload.length()) {
    return false;
  }
  int codePoint = 0;
  for (int j = 0; j < 4; ++j) {
    const int digit = HexDigitToInt(payload[index + 1 + j]);
    if (digit < 0) {
      return false;
    }
    codePoint = (codePoint << 4) | digit;
  }
  index += 4;  // Caller will increment once more in loop

  if (codePoint <= 0x7F) {
    value += static_cast<char>(codePoint);
  } else if (codePoint <= 0x7FF) {
    value += static_cast<char>(0xC0 | ((codePoint >> 6) & 0x1F));
    value += static_cast<char>(0x80 | (codePoint & 0x3F));
  } else {
    value += static_cast<char>(0xE0 | ((codePoint >> 12) & 0x0F));
    value += static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F));
    value += static_cast<char>(0x80 | (codePoint & 0x3F));
  }
  return true;
}
