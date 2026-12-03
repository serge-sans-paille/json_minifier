#include "json_minifier.h"

// testing function
template <std::size_t N>
consteval bool is_same(std::array<char, N> out, const char (&ref)[N]) {
  for (std::size_t i = 0; i < N; ++i)
    if (out[i] != ref[i])
      return false;
  return true;
}

// Example from https://en.wikipedia.org/wiki/JSON
constexpr const char json_data[] = R"(
{
  "first_name": "John",
  "last_name": "Smith",
  "is_alive": true,
  "age": 27,
  "address": {
    "street_address": "21 2nd Street",
    "city": "New York",
    "state": "NY",
    "postal_code": "10021-3100"
  },
  "phone_numbers": [
    {
      "type": "home",
      "number": "212 555-1234"
    },
    {
      "type": "office",
      "number": "646 555-4567"
    }
  ],
  "children": [
    "Catherine",
    "Thomas",
    "Trevor"
  ],
  "spouse": null
})";

constexpr auto minified_json_data = json_minifier::minifier<json_data>();
constexpr char minified_json_data_ref[] =
    R"({"first_name":"John","last_name":"Smith","is_alive":true,"age":27,"address":{"street_address":"21 2nd Street","city":"New York","state":"NY","postal_code":"10021-3100"},"phone_numbers":[{"type":"home","number":"212 555-1234"},{"type":"office","number":"646 555-4567"}],"children":["Catherine","Thomas","Trevor"],"spouse":null})";
static_assert(is_same(minified_json_data, minified_json_data_ref));
