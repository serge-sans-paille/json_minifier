#ifndef JSON_MINIFIER_H
#define JSON_MINIFIER_H

#include <array>

namespace json_minifier {

namespace detail {

template <std::size_t N> struct literal_string {
  constexpr literal_string(const char (&s)[N]) : data(std::to_array(s)) {}
  constexpr char operator[](std::size_t index) const { return data[index]; }
  constexpr std::size_t size() const { return N; }
  const std::array<char, N> data;
};

consteval bool is_blank(char c) {
  return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

template <literal_string s, class T, class F>
consteval T minifier_helper(T acc, F update) {
  bool in_string = false;
  bool in_escape = false;
  for (std::size_t i = 0; i < s.size(); ++i) {
    char c = s[i];
    if (in_string) {
      update(c, acc);
      if (!in_escape) {
        in_escape = c == '\\';
        in_string = c != '"';
      }
    } else if (!is_blank(c)) {
      update(c, acc);
      in_string = c == '"';
    }
  }
  return acc;
}
} // namespace detail

template <detail::literal_string s> consteval auto minifier() {
  constexpr std::size_t packed_size =
      detail::minifier_helper<s>(0uL, [](char, unsigned long &l) { l += 1; });
  std::array<char, packed_size> out = {};
  detail::minifier_helper<s>(
      0uL, [&out](char c, unsigned long &i) { out[i++] = c; });
  return out;
}

} // namespace json_minifier

#endif
