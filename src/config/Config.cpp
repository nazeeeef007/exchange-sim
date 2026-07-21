#include "config/Config.hpp"

#include <fstream>
#include <sstream>

namespace exchange::config {

std::optional<Config> Config::loadFromFile(const std::string& path) {
    std::ifstream input(path);
    if (!input) {
        return std::nullopt;
    }

    std::stringstream buffer;
    buffer << input.rdbuf();
    return parse(buffer.str());
}

std::optional<Config> Config::parse(const std::string& text) {
    Config config;
    std::istringstream input(text);
    std::string line;

    while (std::getline(input, line)) {
        line = trim(line);

        if (line.empty() || line[0] == '#') {
            continue;
        }

        const std::size_t separator = line.find('=');
        if (separator == std::string::npos) {
            return std::nullopt;
        }

        const std::string key = trim(line.substr(0, separator));
        const std::string value = trim(line.substr(separator + 1));

        if (key.empty()) {
            return std::nullopt;
        }

        config.values[key] = value;
    }

    return config;
}

bool Config::has(const std::string& key) const {
    return values.find(key) != values.end();
}

std::optional<std::string> Config::getString(const std::string& key) const {
    const auto valueIt = values.find(key);
    if (valueIt == values.end()) {
        return std::nullopt;
    }

    return valueIt->second;
}

std::string Config::getStringOr(const std::string& key, const std::string& fallback) const {
    const auto value = getString(key);
    if (!value) {
        return fallback;
    }

    return *value;
}

std::optional<int> Config::getInt(const std::string& key) const {
    const auto value = getString(key);
    if (!value) {
        return std::nullopt;
    }

    try {
        std::size_t parsedChars = 0;
        const int parsedValue = std::stoi(*value, &parsedChars);

        if (parsedChars != value->size()) {
            return std::nullopt;
        }

        return parsedValue;
    } catch (...) {
        return std::nullopt;
    }
}

int Config::getIntOr(const std::string& key, int fallback) const {
    const auto value = getInt(key);
    if (!value) {
        return fallback;
    }

    return *value;
}

std::string Config::trim(const std::string& value) {
    const std::size_t start = value.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return "";
    }

    const std::size_t end = value.find_last_not_of(" \t\r\n");
    return value.substr(start, end - start + 1);
}

} // namespace exchange::config

