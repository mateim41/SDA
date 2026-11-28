#ifndef POLISH_NOTATION_HPP
#define POLISH_NOTATION_HPP

#include <string>
#include <string_view>

// 1 + (2 * 3 - 4 / 5 * 9) / 2 - 4 - 6
std::string ConvertToPostFixed(std::string_view expresie);
double EvaluatePostFixed(std::string_view post_fixed);
std::string ConvertFromPostToPreFixed(std::string_view post_fixed);
double EvaluatePreFixed(std::string_view pre_fixed);

#endif // POLISH_NOTATION_HPP