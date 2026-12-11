#include "message_sender.h"
#include <boost/asio/ip/tcp.hpp>
#include <boost/beast.hpp>
#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <iostream>
#include <ostream>

namespace beast = boost::beast;         // from <boost/beast.hpp>
namespace http = beast::http;           // from <boost/beast/http.hpp>
namespace websocket = beast::websocket; // from <boost/beast/websocket.hpp>
namespace net = boost::asio;            // from <boost/asio.hpp>
using tcp = boost::asio::ip::tcp;       // from <boost/asio/ip/tcp.hpp>

namespace wsg {

void read(websocket::stream<tcp::socket> &ws, beast::flat_buffer &buffer) {
  try {
    auto n_bytes = ws.read(buffer);
    if (n_bytes == 0) {
      return;
    }
  } catch (beast::system_error const &se) {
    // This indicates that the session was closed
    if (se.code() != websocket::error::closed)
      std::cerr << "Error: " << se.code().message() << std::endl;
  }
}

void handler(tcp::socket socket) {
  websocket::stream<tcp::socket> ws{std::move(socket)};

  ws.set_option(
      websocket::stream_base::decorator([](websocket::response_type &res) {
        res.set(http::field::server, std::string(BOOST_BEAST_VERSION_STRING) +
                                         " websocket-server-sync");
      }));

  ws.accept();
  while (true) {
    beast::flat_buffer buffer;
    read(ws, buffer);
    ws.text(true);
    std::string_view view(static_cast<const char *>(buffer.data().data()),
                          buffer.size());
    if (view == R"({"message_type":"create_grid_request","rows":5,"cols":5})") {
      ws.write(net::buffer(std::string_view(R"json({
        "message_type": "create_grid_response",
        "rows": 5,
        "cols": 5,
        "grid": [
          ["0", "1", "2", "3", "4"],
          ["1", "2", "3", "4", "5"],
          ["2", "3", "4", "5", "6"],
          ["3", "4", "5", "6", "7"],
          ["4", "5", "6", "7", "8"]
        ]
      })json")));
    } else {
      ws.write(buffer.data());
    }
  }
}
} // namespace wsg

MessageSender::MessageSender(const std::string &addr, const unsigned short port)
    : addr(addr), port(port) {}

void MessageSender::run() {
  const auto address = net::ip::make_address(addr);
  net::io_context ioc{/*concurrency_hint=*/
                      1};
  tcp::acceptor acceptor{ioc, {address, port}};

  while (true) {
    tcp::socket socket{ioc};
    acceptor.accept(socket);
    try {
      wsg::handler(std::move(socket));
    } catch (beast::system_error const &se) {
      if (se.code() != websocket::error::closed &&
          se.code() != net::error::eof &&
          se.code() != net::error::connection_reset &&
          se.code() != net::error::operation_aborted) {
        throw se;
      }
    }
  }
}

// void MessageSender::send_message(const Message &msg) {
//   // send(serialize(msg));
// }

// std::unique_ptr<Message> MessageSender::receive_message() {
//   // to do
// }