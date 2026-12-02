// SPDX-License-Identifier: MIT
#pragma once

#include "config.hpp"

#include <CLProtocol/CLProtocol.h>
#include <CLProtocol/ClAllSerial.h>
#include <CLProtocol/ISerial.h>

#include <cstddef>
#include <memory>
#include <optional>
#include <stdexcept>

namespace clprotocol {

class SerialLibrary;
class ProtocolLibrary;

struct CameraInfo {
    std::uint32_t channel;
    std::string protocol_id;
    std::string short_id;
    std::string manufacturer;
    std::string model;
    std::string version;
    std::string serial;

    /// @brief Compare camera identity on the serial interface.
    /// @param[in] other Camera identity to compare.
    /// @return True if channel and full CLProtocol DeviceID match.
    bool operator==(const CameraInfo &other) const {
        return channel == other.channel && protocol_id == other.protocol_id;
    }
};

class ProtocolError : public std::runtime_error {
public:
    /// @brief Store a CLProtocol error code with its diagnostic.
    /// @param[in] status Native CLProtocol status code.
    /// @param[in] message Diagnostic text.
    ProtocolError(CLINT32 status, const std::string &message);
    CLINT32 status;
};

class CameraConnection {
public:
    /// @brief Open a serial channel and probe the selected CLProtocol camera.
    /// @param[in,out] serial Serial library that must outlive the connection.
    /// @param[in,out] protocol Provider library that must outlive the connection.
    /// @param[in] channel Zero-based serial port index.
    /// @param[in] port Provider and DeviceID template for this port.
    /// @param[in] known Previously discovered identity to probe, or nullptr to use the
    ///   template.
    /// @param[in] timeout Probe timeout in milliseconds.
    /// @throws ProtocolError If the provider rejects the probe.
    CameraConnection(SerialLibrary &serial, ProtocolLibrary &protocol, std::uint32_t channel,
                     const PortConfig &port, const CameraInfo *known, std::uint32_t timeout);
    /// @brief Disconnect the provider and close the serial port.
    ~CameraConnection();

    /// @brief Get the identity returned by the camera probe.
    /// @return Reference valid while the camera connection is open.
    const CameraInfo &identity() const { return identity_; }
    /// @brief List the XML descriptions offered by the connected provider.
    /// @return Advertised XML identifiers in provider order.
    /// @throws ProtocolError On provider failure.
    std::vector<std::string> xml_ids();
    /// @brief Obtain an advertised XML description.
    /// @param[in] id Identifier returned by xml_ids().
    /// @return Raw provider XML bytes.
    /// @throws ProtocolError On provider failure.
    std::vector<char> xml(const std::string &id);
    /// @brief Read bytes from a camera register through the provider.
    /// @param[in] address First register byte address.
    /// @param[out] data Storage for size bytes.
    /// @param[in] size Number of bytes to read.
    /// @param[in] timeout Read timeout in milliseconds.
    /// @throws ProtocolError If the provider reports an error.
    void read(std::uint64_t address, void *data, std::size_t size, std::uint32_t timeout);
    /// @brief Write camera register bytes and complete any asynchronous write.
    /// @param[in] address First register byte address.
    /// @param[in] data Source of size bytes.
    /// @param[in] size Number of bytes to write.
    /// @throws ProtocolError On provider failure or timeout.
    void write(std::uint64_t address, const void *data, std::size_t size);

private:
    class SerialPort;
    std::unique_ptr<SerialPort> serial_;
    ProtocolLibrary &protocol_;
    CLUINT32 cookie_ = 0;
    CameraInfo identity_;
};

class Libraries {
public:
    /// @brief Load CLAllSerial and the CLProtocol providers selected by the configuration.
    /// @param[in] serial_path Serial library path override, or nullptr to use the default
    ///   search.
    /// @param[in] config_path Explicit channel configuration path, or nullptr to use
    ///   registration.
    /// @throws std::runtime_error If a required library or configured provider cannot be
    ///   loaded.
    Libraries(const char *serial_path, const char *config_path);
    /// @brief Release the loaded provider and serial libraries.
    ~Libraries();
    /// @brief Enumerate the Camera Link serial ports.
    /// @return Number of ports reported by the serial library.
    /// @throws ProtocolError If the serial query fails.
    std::uint32_t port_count();
    /// @brief Look up the provider configuration for a serial channel.
    /// @param[in] channel Zero-based serial port index.
    /// @return Configuration owned by this object, or nullptr if no channel assignment applies.
    const PortConfig *port_config(std::uint32_t channel) const;
    /// @brief Probe or reconnect a camera on the configured serial channel.
    /// @param[in] channel Zero-based serial port index.
    /// @param[in] timeout Probe timeout in milliseconds.
    /// @param[in] known Previously discovered camera identity, or nullptr.
    /// @return Owned camera connection. Destroy it before releasing the libraries.
    /// @throws std::out_of_range If the port has no configured provider.
    std::unique_ptr<CameraConnection> connect(std::uint32_t channel, std::uint32_t timeout,
                                               const CameraInfo *known = nullptr);

private:
    std::unique_ptr<SerialLibrary> serial_;
    std::map<std::uint32_t, PortConfig> ports_;
    std::optional<PortConfig> registered_driver_;
    std::map<std::filesystem::path, std::unique_ptr<ProtocolLibrary>> protocols_;
};

inline constexpr std::uint32_t control_timeout_ms = 1000;
inline constexpr std::size_t max_xml_bytes = 16 * 1024 * 1024;

} // namespace clprotocol
