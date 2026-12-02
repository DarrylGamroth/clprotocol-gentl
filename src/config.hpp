// SPDX-License-Identifier: MIT
#pragma once

/// @file

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace clprotocol {

inline constexpr char platform_directory[] = CLPROTOCOL_PLATFORM;

struct PortConfig {
    std::filesystem::path library;
    std::filesystem::path module;
    std::string device_template;
    std::string port_name;
    bool little_endian;
};

/// @brief Read the CLProtocol registration search path.
/// @return Configured GENICAM_CLPROTOCOL directories in search order.
std::vector<std::filesystem::path> registration_roots();
/// @brief Find provider libraries in the platform registration directories.
/// @return Provider filenames mapped to their resolved paths.
std::map<std::filesystem::path, std::filesystem::path> registered_drivers();
/// @brief Load explicit CLProtocol provider assignments for serial channels.
/// @param[in] file Path to the tab-separated configuration file.
/// @return Configuration indexed by zero-based channel.
std::map<std::uint32_t, PortConfig> read_config(const std::filesystem::path &file);
/// @brief Split a string into fields at a delimiter.
/// @param[in] value Character storage that must outlive the returned views.
/// @param[in] separator Field delimiter.
/// @return Views of the fields, including empty fields.
std::vector<std::string_view> split(std::string_view value, char separator);
/// @brief Match a DeviceID exactly or at a component boundary.
/// @param[in] id DeviceID to test.
/// @param[in] device_template Short DeviceID template.
/// @return True if the ID equals the template or extends it at a # separator.
bool matches_template(std::string_view id, std::string_view device_template);

} // namespace clprotocol
