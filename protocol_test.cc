#include "protocol.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <string>
#include <vector>

using testing::Not;
using testing::UnorderedElementsAreArray;

TEST(ProtocolTest, CreateBoardMessageSerialize) {
  CreateBoardMessage cbm(1, 2);
  std::string msg_str = cbm.serialize();
  EXPECT_EQ(msg_str, R"({"message":"create_board","width":1,"height":2})");
}

TEST(ProtocolTest, CreateWordListMessageSerialize) {
  CreateWordListMessage cwlm(1);
  std::string msg_str = cwlm.serialize();
  EXPECT_EQ(msg_str, R"({"message":"create_word_list","num_words":1})");
}