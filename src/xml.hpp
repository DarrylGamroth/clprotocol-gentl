// SPDX-License-Identifier: MIT
#pragma once

#include "protocol.hpp"

#include <gentl_producer_core/port_model.hpp>

namespace clprotocol {

class XmlFiles {
public:
    /// @brief Prepare a private directory and expose the camera's available XML through file
    ///   URLs.
    /// @param[in,out] camera Open camera connection used to obtain XML.
    /// @param[in] port Provider configuration used to match installed XML.
    XmlFiles(CameraConnection &camera, const PortConfig &port);
    /// @brief Remove the private directory and its temporary XML files.
    ~XmlFiles();
    /// @brief Disable copying of the temporary XML ownership.
    XmlFiles(const XmlFiles &) = delete;
    /// @brief Disable copy assignment of temporary XML ownership.
    XmlFiles &operator=(const XmlFiles &) = delete;
    /// @brief Transfer the URL descriptions to the port model.
    /// @return URL descriptors backed by files valid for this object's lifetime.
    std::vector<gentl_producer_core::PortUrlInfo> take_urls() { return std::move(urls_); }

private:
    std::filesystem::path directory_;
    std::vector<gentl_producer_core::PortUrlInfo> urls_;
};

} // namespace clprotocol
