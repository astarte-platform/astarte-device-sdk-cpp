// (C) Copyright 2025, SECO Mind Srl
//
// SPDX-License-Identifier: Apache-2.0

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "astarte_device_sdk/data.hpp"

#if defined(ASTARTE_TRANSPORT_GRPC)
#include "grpc/grpc_converter.hpp"

using astarte::device::Data;
using astarte::device::grpc::gRPCAstarteData;
using astarte::device::grpc::GrpcConverterFrom;
using astarte::device::grpc::GrpcConverterTo;

TEST(AstarteTestConversion, DataToGrpc) {
  int32_t value = 199;
  auto data = Data(value);
  std::unique_ptr<gRPCAstarteData> grpc_individual =
      std::visit(GrpcConverterTo(), data.get_raw_data());
  EXPECT_EQ(grpc_individual->astarte_data_case(), gRPCAstarteData::kInteger);
  EXPECT_EQ(grpc_individual->integer(), value);
  GrpcConverterFrom converter;
  Data original = converter(*grpc_individual).value();
  EXPECT_EQ(original.into<int32_t>(), value);
}

TEST(AstarteTestConversion, ConnectionStateToAndFromGrpc) {
  using astarte::device::ConnectionState;
  using astarte::device::grpc::gRPCConnectionState;

  GrpcConverterTo to_grpc;
  GrpcConverterFrom from_grpc;

  EXPECT_EQ(to_grpc(ConnectionState::kIdle), gRPCConnectionState::CONNECTION_STATE_IDLE);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_IDLE), ConnectionState::kIdle);

  EXPECT_EQ(to_grpc(ConnectionState::kUnregistered),
            gRPCConnectionState::CONNECTION_STATE_UNREGISTERED);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_UNREGISTERED),
            ConnectionState::kUnregistered);

  EXPECT_EQ(to_grpc(ConnectionState::kRegistered),
            gRPCConnectionState::CONNECTION_STATE_REGISTERED);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_REGISTERED),
            ConnectionState::kRegistered);

  EXPECT_EQ(to_grpc(ConnectionState::kConnecting),
            gRPCConnectionState::CONNECTION_STATE_CONNECTING);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_CONNECTING),
            ConnectionState::kConnecting);

  EXPECT_EQ(to_grpc(ConnectionState::kConnected), gRPCConnectionState::CONNECTION_STATE_CONNECTED);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_CONNECTED),
            ConnectionState::kConnected);

  EXPECT_EQ(to_grpc(ConnectionState::kDisconnected),
            gRPCConnectionState::CONNECTION_STATE_DISCONNECTED);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_DISCONNECTED),
            ConnectionState::kDisconnected);

  EXPECT_EQ(to_grpc(ConnectionState::kUnknown), gRPCConnectionState::CONNECTION_STATE_UNKNOWN);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_UNKNOWN), ConnectionState::kUnknown);
  EXPECT_EQ(from_grpc(gRPCConnectionState::CONNECTION_STATE_UNSPECIFIED),
            ConnectionState::kUnknown);
  EXPECT_EQ(from_grpc(static_cast<gRPCConnectionState>(99)), ConnectionState::kUnknown);
}
#endif
