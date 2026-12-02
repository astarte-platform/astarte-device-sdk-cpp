// (C) Copyright 2025, SECO Mind Srl
//
// SPDX-License-Identifier: Apache-2.0

#ifndef DEVICE_GRPC_IMPL_H
#define DEVICE_GRPC_IMPL_H

/**
 * @file private/grpc/device_grpc_impl.hpp
 * @brief Private implementation of the DeviceGrpc class.
 *
 * @details This file contains the declaration of the DeviceGrpcImpl class, which handles
 * the direct interaction with the Astarte gRPC Message Hub, managing the gRPC channel,
 * client context, and event loops.
 */

#include <astarteplatform/msghub/astarte_message.pb.h>
#include <astarteplatform/msghub/message_hub_service.grpc.pb.h>
#include <grpcpp/grpcpp.h>
#include <grpcpp/support/client_interceptor.h>

#include <atomic>
#include <chrono>
#include <filesystem>
#include <list>
#include <memory>
#include <optional>
#include <stop_token>
#include <string>
#include <string_view>
#include <thread>
#include <vector>

#include "astarte_device_sdk/connection_state.hpp"
#include "astarte_device_sdk/data.hpp"
#include "astarte_device_sdk/errors.hpp"
#include "astarte_device_sdk/grpc/device_grpc.hpp"
#include "astarte_device_sdk/msg.hpp"
#include "astarte_device_sdk/object.hpp"
#include "astarte_device_sdk/ownership.hpp"
#include "astarte_device_sdk/property.hpp"
#include "astarte_device_sdk/stored_property.hpp"
#include "shared_queue.hpp"

namespace astarte::device::grpc {

using ::grpc::ClientContext;
using ::grpc::ClientReader;

using gRPCMessageHub = astarteplatform::msghub::MessageHub;
using gRPCMessageHubEvent = astarteplatform::msghub::MessageHubEvent;

/**
 * @brief Implementation class for the gRPC-based Astarte device.
 *
 * @details Implements the logic declared in DeviceGrpc using the PIMPL idiom.
 * It manages the lifecycle of the gRPC connection, processes incoming events,
 * and converts data between SDK types and Protobuf messages.
 */
struct DeviceGrpc::DeviceGrpcImpl {
 public:
  /**
   * @brief Constructs a DeviceGrpcImpl instance.
   * @param[in] server_addr The gRPC server address for the Astarte message hub.
   * @param[in] node_uuid The unique identifier for the device connection.
   */
  DeviceGrpcImpl(std::string server_addr, std::string node_uuid);

  /// @brief Destructor for the implementation class.
  ~DeviceGrpcImpl();

  /// @brief DeviceGrpcImpl is non-copyable.
  DeviceGrpcImpl(DeviceGrpcImpl& other) = delete;

  /// @brief DeviceGrpcImpl is non-moveable.
  DeviceGrpcImpl(DeviceGrpcImpl&& other) = delete;

  /// @brief DeviceGrpcImpl is non-copyable.
  auto operator=(DeviceGrpcImpl& other) -> DeviceGrpcImpl& = delete;

  /// @brief DeviceGrpcImpl is non-moveable.
  auto operator=(DeviceGrpcImpl&& other) -> DeviceGrpcImpl& = delete;

  /**
   * @brief Parses an interface definition from a JSON file and adds it to the device.
   * @details The file content is read and stored internally. It will be registered
   * with Astarte during the connection phase.
   *
   * @param[in] json_file The filesystem path to the .json interface file.
   * @return An expected containing void on success or Error on failure.
   */
  auto add_interface_from_file(const std::filesystem::path& json_file)
      -> astarte_tl::expected<void, Error>;

  /**
   * @brief Parses an interface definition from a JSON string and adds it to the device.
   *
   * @param[in] json The interface definition as a JSON string view.
   * @return An expected containing void on success or Error on failure.
   */
  auto add_interface_from_str(std::string_view json) -> astarte_tl::expected<void, Error>;

  /**
   * @brief Removes an installed interface.
   *
   * @param[in] interface_name The name of the interface to remove.
   * @return An expected containing void on success or Error on failure.
   */
  auto remove_interface(const std::string& interface_name) -> astarte_tl::expected<void, Error>;

  /**
   * @brief Connects the device to Astarte.
   * @details Initializes the gRPC channel and starts a dedicated management thread that
   * handles connection persistence and incoming message streaming.
   *
   * @return An expected containing void on success or Error on failure.
   */
  auto connect() -> astarte_tl::expected<void, Error>;

  /**
   * @brief Checks if the device is connected to Astarte.
   * @return True if the device is connected to Astarte, false otherwise.
   */
  [[nodiscard]] auto is_connected() const -> bool;

  /**
   * @brief Checks registration status.
   * @return True if the device is registered with Astarte, false otherwise.
   */
  [[nodiscard]] auto is_registered() const -> bool;

  /**
   * @brief Gets the current connection state of the device.
   * @return The connection state of the device.
   */
  [[nodiscard]] auto get_connection_state() const -> ConnectionState;

  /**
   * @brief Queries the message hub via RPC to check if the device is registered with Astarte.
   * @return An expected containing bool on success or Error on failure.
   */
  auto query_is_registered() -> astarte_tl::expected<bool, Error>;

  /**
   * @brief Queries the message hub via RPC to check if the device is connected with Astarte.
   * @return An expected containing bool on success or Error on failure.
   */
  auto query_is_connected() -> astarte_tl::expected<bool, Error>;

  /**
   * @brief Queries the message hub via RPC to get the device connection state.
   * @return An expected containing ConnectionState on success or Error on failure.
   */
  auto query_connection_state() -> astarte_tl::expected<ConnectionState, Error>;

  /**
   * @brief Disconnects from the Astarte message hub.
   * @details Gracefully terminates the connection by sending a Detach message and stopping
   * the background connection thread.
   *
   * @return An expected containing void on success or Error on failure.
   */
  auto disconnect() -> astarte_tl::expected<void, Error>;

  /**
   * @brief Sends an individual datastream value to an interface.
   *
   * @param[in] interface_name The name of the interface to send data to.
   * @param[in] path The path within the interface (e.g., "/endpoint/value").
   * @param[in] data The data point to send.
   * @param[in] timestamp An optional timestamp for the data point.
   * @return An expected containing void on success or Error on failure.
   */
  auto send_individual(std::string_view interface_name, std::string_view path, const Data& data,
                       const std::chrono::system_clock::time_point* timestamp)
      -> astarte_tl::expected<void, Error>;

  /**
   * @brief Sends a datastream object to an interface.
   *
   * @param[in] interface_name The name of the interface to send data to.
   * @param[in] path The base path for the object within the interface.
   * @param[in] object The key-value map representing the object to send.
   * @param[in] timestamp An optional timestamp for the data.
   * @return An expected containing void on success or Error on failure.
   */
  auto send_object(std::string_view interface_name, std::string_view path,
                   const DatastreamObject& object,
                   const std::chrono::system_clock::time_point* timestamp)
      -> astarte_tl::expected<void, Error>;

  /**
   * @brief Sets a device property on an interface.
   *
   * @param[in] interface_name The name of the interface where the property is defined.
   * @param[in] path The path of the property to set.
   * @param[in] data The value to set for the property.
   * @return An expected containing void on success or Error on failure.
   */
  auto set_property(std::string_view interface_name, std::string_view path, const Data& data)
      -> astarte_tl::expected<void, Error>;

  /**
   * @brief Unsets a device property on an interface.
   * @details Sends a message to the server to clear (delete) the value of a specific property.
   *
   * @param[in] interface_name The name of the interface where the property is defined.
   * @param[in] path The path of the property to unset.
   * @return An expected containing void on success or Error on failure.
   */
  auto unset_property(std::string_view interface_name, std::string_view path)
      -> astarte_tl::expected<void, Error>;

  /**
   * @brief Polls for a new message received from the message hub.
   * @details Checks the internal queue for parsed messages received from the server.
   * Blocks execution until a message arrives or the timeout occurs.
   *
   * @param[in] timeout The maximum duration to block waiting for a message.
   * @return An std::optional containing a Message if one was available, otherwise std::nullopt.
   */
  auto poll_incoming(const std::chrono::milliseconds& timeout) -> std::optional<Message>;

  /**
   * @brief Gets all stored properties matching the input filter.
   *
   * @param[in] ownership Optional ownership filter.
   * @return An expected containing the list of properties on success or Error on failure.
   */
  auto get_all_properties(const std::optional<Ownership>& ownership)
      -> astarte_tl::expected<std::list<StoredProperty>, Error>;

  /**
   * @brief Gets stored properties matching the interface.
   *
   * @param[in] interface_name The name of the interface for the property.
   * @return An expected containing the list of properties on success or Error on failure.
   */
  auto get_properties(std::string_view interface_name)
      -> astarte_tl::expected<std::list<StoredProperty>, Error>;

  /**
   * @brief Gets a single stored property matching the interface name and path.
   *
   * @param[in] interface_name The name of the interface for the property.
   * @param[in] path Exact path for the property.
   * @return An expected containing the property on success or Error on failure.
   */
  auto get_property(std::string_view interface_name, std::string_view path)
      -> astarte_tl::expected<PropertyIndividual, Error>;

 private:
  struct AttachResult {
    std::unique_ptr<ClientContext> context;
    std::unique_ptr<ClientReader<gRPCMessageHubEvent>> reader;
  };
  void setup_grpc_channel();
  auto perform_attach() -> astarte_tl::expected<AttachResult, Error>;
  auto connection_attempt(const std::stop_token& token) -> astarte_tl::expected<void, Error>;
  auto handle_events(const std::stop_token& token, std::unique_ptr<ClientContext> context,
                     std::unique_ptr<ClientReader<gRPCMessageHubEvent>> reader)
      -> astarte_tl::expected<void, Error>;
  static auto parse_message_hub_event(const gRPCMessageHubEvent& event)
      -> astarte_tl::expected<Message, Error>;
  auto connection_loop(const std::stop_token& token) -> astarte_tl::expected<void, Error>;
  void update_connection_state(astarteplatform::msghub::ConnectionState grpc_state);
  void fetch_initial_state();

  std::string server_addr_;
  std::string node_uuid_;
  std::unique_ptr<gRPCMessageHub::Stub> stub_;
  std::vector<std::string> interfaces_bins_;
  std::optional<std::jthread> connection_thread_;
  std::atomic<ConnectionState> connection_state_{ConnectionState::kIdle};
  std::atomic_bool registered_{false};
  std::atomic_bool connected_{false};
  std::atomic_bool attached_{false};
  std::stop_source ssource_;
  std::atomic_bool grpc_stream_error_{false};
  SharedQueue<Message> rcv_queue_;
};

}  // namespace astarte::device::grpc

#endif  // DEVICE_GRPC_IMPL_H
