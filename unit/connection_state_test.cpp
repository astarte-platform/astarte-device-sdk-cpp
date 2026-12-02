// (C) Copyright 2026, SECO Mind Srl
//
// SPDX-License-Identifier: Apache-2.0

#include "astarte_device_sdk/connection_state.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sstream>

#include "astarte_device_sdk/formatter.hpp"

using astarte::device::connection_state_from_str;
using astarte::device::ConnectionState;

TEST(AstarteTestConnectionState, EnumAliases) {
  EXPECT_EQ(ConnectionState::Idle, ConnectionState::kIdle);
  EXPECT_EQ(ConnectionState::Unregistered, ConnectionState::kUnregistered);
  EXPECT_EQ(ConnectionState::Registered, ConnectionState::kRegistered);
  EXPECT_EQ(ConnectionState::Connecting, ConnectionState::kConnecting);
  EXPECT_EQ(ConnectionState::Connected, ConnectionState::kConnected);
  EXPECT_EQ(ConnectionState::Disconnected, ConnectionState::kDisconnected);
  EXPECT_EQ(ConnectionState::Unknown, ConnectionState::kUnknown);
}

TEST(AstarteTestConnectionState, FromStringSuccess) {
  auto idle = connection_state_from_str("Idle");
  ASSERT_TRUE(idle.has_value());
  EXPECT_EQ(idle.value(), ConnectionState::kIdle);

  auto unregistered = connection_state_from_str("Unregistered");
  ASSERT_TRUE(unregistered.has_value());
  EXPECT_EQ(unregistered.value(), ConnectionState::kUnregistered);

  auto registered = connection_state_from_str("Registered");
  ASSERT_TRUE(registered.has_value());
  EXPECT_EQ(registered.value(), ConnectionState::kRegistered);

  auto connecting = connection_state_from_str("Connecting");
  ASSERT_TRUE(connecting.has_value());
  EXPECT_EQ(connecting.value(), ConnectionState::kConnecting);

  auto connected = connection_state_from_str("Connected");
  ASSERT_TRUE(connected.has_value());
  EXPECT_EQ(connected.value(), ConnectionState::kConnected);

  auto disconnected = connection_state_from_str("Disconnected");
  ASSERT_TRUE(disconnected.has_value());
  EXPECT_EQ(disconnected.value(), ConnectionState::kDisconnected);

  auto unknown = connection_state_from_str("Unknown");
  ASSERT_TRUE(unknown.has_value());
  EXPECT_EQ(unknown.value(), ConnectionState::kUnknown);
}

TEST(AstarteTestConnectionState, FromStringFailure) {
  auto invalid = connection_state_from_str("InvalidState");
  EXPECT_FALSE(invalid.has_value());

  auto empty = connection_state_from_str("");
  EXPECT_FALSE(empty.has_value());
}

TEST(AstarteTestConnectionState, Formatting) {
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kIdle), "Idle");
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kUnregistered), "Unregistered");
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kRegistered), "Registered");
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kConnecting), "Connecting");
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kConnected), "Connected");
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kDisconnected), "Disconnected");
  EXPECT_EQ(astarte_fmt::format("{}", ConnectionState::kUnknown), "Unknown");
  EXPECT_EQ(astarte_fmt::format("{}", static_cast<ConnectionState>(99)), "Unknown");
}

TEST(AstarteTestConnectionState, StreamOperator) {
  std::stringstream ss;
  ss << ConnectionState::kConnected;
  EXPECT_EQ(ss.str(), "Connected");

  ss.str("");
  ss << ConnectionState::kDisconnected;
  EXPECT_EQ(ss.str(), "Disconnected");
}
