// (C) Copyright 2026, SECO Mind Srl
//
// SPDX-License-Identifier: Apache-2.0

#ifndef ASTARTE_DEVICE_SDK_CONNECTION_STATE_H
#define ASTARTE_DEVICE_SDK_CONNECTION_STATE_H

/**
 * @file astarte_device_sdk/connection_state.hpp
 * @brief Connection state definitions for communication with Astarte.
 */

#include <cstdint>
#include <ostream>
#include <string>
#include <string_view>

#include "astarte_device_sdk/errors.hpp"
#include "astarte_device_sdk/formatter.hpp"

namespace astarte::device {

/// @brief Connection state of the device with Astarte.
enum ConnectionState : int8_t {
  /// @brief Initial connection state when the device starts up.
  kIdle = 1,
  /// @brief Alias for kIdle.
  Idle = kIdle,
  /// @brief The device is not yet registered with Astarte.
  kUnregistered = 2,
  /// @brief Alias for kUnregistered.
  Unregistered = kUnregistered,
  /// @brief The device is registered after pairing, but not yet connected.
  kRegistered = 3,
  /// @brief Alias for kRegistered.
  Registered = kRegistered,
  /// @brief Connection with Astarte has started.
  kConnecting = 4,
  /// @brief Alias for kConnecting.
  Connecting = kConnecting,
  /// @brief Device successfully connected with Astarte.
  kConnected = 5,
  /// @brief Alias for kConnected.
  Connected = kConnected,
  /// @brief Device disconnected from Astarte, e.g. on error.
  kDisconnected = 6,
  /// @brief Alias for kDisconnected.
  Disconnected = kDisconnected,
  /// @brief The device is in an unknown connection state (for forward compatibility).
  kUnknown = 7,
  /// @brief Alias for kUnknown.
  Unknown = kUnknown
};

/**
 * @brief Converts a string to a ConnectionState enum.
 *
 * @param[in] state The string representation of the connection state.
 * @return An expected containing the ConnectionState on success or Error on failure.
 */
inline auto connection_state_from_str(std::string_view state)
    -> astarte_tl::expected<ConnectionState, Error> {
  if (state == "Idle" || state == "idle") {
    return ConnectionState::kIdle;
  }
  if (state == "Unregistered" || state == "unregistered") {
    return ConnectionState::kUnregistered;
  }
  if (state == "Registered" || state == "registered") {
    return ConnectionState::kRegistered;
  }
  if (state == "Connecting" || state == "connecting") {
    return ConnectionState::kConnecting;
  }
  if (state == "Connected" || state == "connected") {
    return ConnectionState::kConnected;
  }
  if (state == "Disconnected" || state == "disconnected") {
    return ConnectionState::kDisconnected;
  }
  if (state == "Unknown" || state == "unknown") {
    return ConnectionState::kUnknown;
  }
  return astarte_tl::unexpected(
      InvalidInputError("connection state not valid: " + std::string(state)));
}

}  // namespace astarte::device

/// @brief astarte_fmt::formatter specialization for astarte::device::ConnectionState.
template <>
struct astarte_fmt::formatter<astarte::device::ConnectionState> {
  /**
   * @brief Parses the format string. Default implementation.
   *
   * @tparam ParseContext The type of the parse context.
   * @param[in,out] ctx The parse context.
   * @return An iterator to the end of the parsed range.
   */
  template <typename ParseContext>
  constexpr auto parse(ParseContext& ctx) const {
    return ctx.begin();
  }

  /**
   * @brief Formats the astarte::device::ConnectionState enum.
   *
   * @tparam FormatContext The type of the format context.
   * @param[in] state The ConnectionState to format.
   * @param[in,out] ctx The format context.
   * @return An iterator to the end of the output.
   */
  template <typename FormatContext>
  auto format(const astarte::device::ConnectionState& state, FormatContext& ctx) const {
    auto out = ctx.out();
    std::string_view name = "Unknown";

    switch (state) {
      case astarte::device::ConnectionState::kIdle:
        name = "Idle";
        break;
      case astarte::device::ConnectionState::kUnregistered:
        name = "Unregistered";
        break;
      case astarte::device::ConnectionState::kRegistered:
        name = "Registered";
        break;
      case astarte::device::ConnectionState::kConnecting:
        name = "Connecting";
        break;
      case astarte::device::ConnectionState::kConnected:
        name = "Connected";
        break;
      case astarte::device::ConnectionState::kDisconnected:
        name = "Disconnected";
        break;
      case astarte::device::ConnectionState::kUnknown:
      default:
        name = "Unknown";
        break;
    }

    return astarte_fmt::format_to(out, "{}", name);
  }
};

/**
 * @brief Stream insertion operator for ConnectionState.
 *
 * @param[in,out] out The output stream.
 * @param[in] state The ConnectionState enum to output.
 * @return A reference to the output stream.
 */
inline auto operator<<(std::ostream& out, const astarte::device::ConnectionState state)
    -> std::ostream& {
  out << astarte_fmt::format("{}", state);
  return out;
}

#endif  // ASTARTE_DEVICE_SDK_CONNECTION_STATE_H
