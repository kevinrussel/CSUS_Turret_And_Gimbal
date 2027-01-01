#include <nlohmann/json.hpp>
#include "logging.hpp"
#include <map>
#include <string>
#include <stdexcept>
#include <fstream>

const std::map<std::string, Level> levels = {
    {"DEBUG", Level::Debug},
    {"INFO",  Level::Info},
    {"WARNING", Level::Warning},
    {"ERROR", Level::Error}
};


Config loadConfig(const std::string& config_path) {
    std::ifstream config_file(config_path);
    nlohmann::json config_json;
    
    if (!config_file.is_open()) {
        throw std::runtime_error("Could not open config file: " + config_path);
    }

    config_file >> config_json;

    if (config_json.is_null()) {
        throw std::runtime_error("Config file is empty or invalid JSON: " + config_path);
    }

    if (!config_json.is_object()) {
        throw std::runtime_error("Config file must be a JSON object: " + config_path);
    }

    if (!config_json.contains("outputDir") || !config_json.contains("minLevel")) {
        throw std::runtime_error("Config file is missing required fields: " + config_path);
    }

    if (config_json["outputDir"] == "" || !config_json["outputDir"].is_string()) {
        throw std::runtime_error("Config file field 'outputDir' must be a non-empty string: " + config_path);
    }


    if (config_json["minLevel"].is_string()) {
        std::string min_level_str = config_json["minLevel"];
        if (levels.find(min_level_str) == levels.end()) {
            throw std::runtime_error("Config file field 'minLevel' has invalid value: " + min_level_str + "Valid values are: DEBUG, INFO, WARNING, ERROR");
        }
    } else {
        throw std::runtime_error("Config file field 'minLevel' must be a string: " + config_path);
    }

    Config config;
    config.outputDir = config_json["outputDir"];
    config.minLevel = levels.at(config_json["minLevel"]);

    return config;



}