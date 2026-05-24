#pragma once

#include <string>

class Message {
public:
  void send_message();
  void read_message();
  virtual std::string serialize() const = 0;

private:
  //   void determine_message_type();

  //   std::string msg;

  //   std::string msg_type;
};

class CreateBoardMessage final : public Message {
public:
  CreateBoardMessage(int width, int height);

  std::string serialize() const override;

  //"message type: create_board, w: 4, h: 3\n"

private:
  int width;
  int height;
};

class CreateWordListMessage final : public Message {
public:
  CreateWordListMessage(int num_words);

  std::string serialize() const override;

private:
  int num_words;
};

inline void test() {
  const CreateBoardMessage cbm(1, 1);
  cbm.serialize();
}