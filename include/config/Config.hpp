#pragma once
/**
 * @file Config.hpp
 *
 * Small key-value configuration loader.
 *
 * The exchange simulator needs configurable limits and paths without changing
 * code. This module intentionally starts with a simple text format:
 *
 * key=value
 *
 * Blank lines and lines beginning with '#' are ignored.
 */
#include <optional>
#include <string>
#include <unordered_map>

namespace exchange::config {

class Config {
public:
    static std::optional<Config> loadFromFile(const std::string& path);
    static std::optional<Config> parse(const std::string& text);

    bool has(const std::string& key) const;
    std::optional<std::string> getString(const std::string& key) const;
    std::string getStringOr(const std::string& key, const std::string& fallback) const;
    std::optional<int> getInt(const std::string& key) const;
    int getIntOr(const std::string& key, int fallback) const;

private:
    static std::string trim(const std::string& value);

    std::unordered_map<std::string, std::string> values;
};

} // namespace exchange::config

