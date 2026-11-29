#include <emscripten/bind.h>

#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "dict.h"
#include "grid.h"
#include "word_search.h"

namespace {

struct CaptureOutput {
  std::ostringstream buffer;
  std::streambuf *old_out;
  CaptureOutput() : old_out(std::cout.rdbuf(buffer.rdbuf())) {}
  ~CaptureOutput() { std::cout.rdbuf(old_out); }
};

} // namespace

// dict_text: one word per line
// grid_text: letters separated by single spaces, one row per line
std::string solve(const std::string &dict_text, const std::string &grid_text) {
  std::vector<std::string> words;
  std::istringstream dict_stream(dict_text);
  std::string line;
  while (std::getline(dict_stream, line)) {
    // trim stray whitespace / Windows line endings
    while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
      line.pop_back();
    if (!line.empty())
      words.push_back(line);
  }

  std::vector<std::vector<char>> rows;
  std::istringstream grid_stream(grid_text);
  while (std::getline(grid_stream, line)) {
    std::istringstream row_stream(line);
    std::vector<char> row;
    char c;
    while (row_stream >> c)
      row.push_back(c);
    if (!row.empty())
      rows.push_back(row);
  }

  if (words.empty() || rows.empty())
    return "Please enter both a dictionary and a grid.";

  wsg::Dict dict(words);
  wsg::Grid grid(rows);
  wsg::WordSearchGrid search(dict, grid);

  CaptureOutput capture;
  search.look_for_dict_words_in_grid();
  search.print_words_found();
  return capture.buffer.str();
}

EMSCRIPTEN_BINDINGS(word_search) { emscripten::function("solve", &solve); }