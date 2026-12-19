#pragma once
#include <string>
namespace sf {
enum class Language { Chinese, English };
// Exact authored strings plus stable dynamic-label patterns. Gameplay identifiers
// and save data always remain language independent.
std::string translate(const std::string& text, Language language);
}
