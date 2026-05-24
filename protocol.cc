#include "protocol.h"
#include <sstream>

CreateBoardMessage::CreateBoardMessage(int width, int height)
    : width(width), height(height) {}

std::string CreateBoardMessage::serialize() const {
  std::ostringstream msg;
  msg << R"({"message":"create_board","width":)" << width << R"(,"height":)"
      << height << R"(})";
  return msg.str();
}

CreateWordListMessage::CreateWordListMessage(int num_words)
    : num_words(num_words) {}

std::string CreateWordListMessage::serialize() const {
  std::ostringstream msg;
  msg << R"({"message":"create_word_list","num_words":)" << num_words << R"(})";
  return msg.str();
}