#pragma once

#include "protocol.h"
#include <memory>

class MessageSender {
public:
  MessageSender(const std::string &addr, unsigned short port);
  void run();
  //   void send_message(const Message &msg);
  //   std::unique_ptr<Message> receive_message();

private:
  std::string addr;
  unsigned short port;
};