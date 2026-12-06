// Дополнительная команда best выводит максимальный балл среди всех записей в журнале.
// Если журнал пуст, выбрасывает исключение StateError.

#include <algorithm>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

class LabError : public std::exception {
private:
  std::string message_;
public:
  explicit LabError(std::string message)
    : message_(std::move(message)) {}
  const char* what() const noexcept override {
    return message_.c_str();
  }
};

class ParseError : public LabError {
public:
  explicit ParseError(const std::string& message)
    : LabError(message) {}
};

class RangeError : public LabError {
public:
  explicit RangeError(const std::string& message)
    : LabError(message) {}
};

class StateError : public LabError {
public:
  explicit StateError(const std::string& message)
    : LabError(message) {}
};

class Journal {
private:
  std::vector<std::pair<int, int>> journal_;
public:
  Journal() = default;

  void add(int id, int score) {
    if (id < 0 || score < 0 || score > 10) {
      throw RangeError("score out of range");
    }
    journal_.emplace_back(id, score);
  }

  void undo() {
    if (journal_.empty()) {
      throw StateError("nothing to undo");
    }
    journal_.pop_back();
  }

  void list() const {
    if (journal_.empty()) {
      std::cout << "(empty)\n";
      return;
    }
    for (std::size_t i = 0; i < journal_.size(); ++i) {
      std::cout << journal_[i].first << ":" << journal_[i].second;
      if (i + 1 < journal_.size()) {
        std::cout << " ";
      }
    }
    std::cout << "\n";
  }

  void best() const {
    if (journal_.empty()) {
      throw StateError("journal is empty");
    }
    int best_mark = std::max_element(
        journal_.begin(), journal_.end(),
        [](const auto& a, const auto& b) { return a.second < b.second; }
    )->second;
    std::cout << best_mark << "\n";
  }
};

int main() {
  Journal journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) {
      continue;
    }
    if (cmd == "stop") {
      break;
    }

    try {
      if (cmd == "add") {
        int id = 0;
        int score = 0;
        std::string extra;
        if (!(iss >> id >> score) || (iss >> extra)) {
          throw ParseError("invalid arguments");
        }
        journal.add(id, score);
      } else if (cmd == "undo") {
        std::string extra;
        if (iss >> extra) {
          throw ParseError("unexpected arguments");
        }
        journal.undo();
      } else if (cmd == "list") {
        std::string extra;
        if (iss >> extra) {
          throw ParseError("unexpected arguments");
        }
        journal.list();
      } else if (cmd == "best") {
        std::string extra;
        if (iss >> extra) {
          throw ParseError("unexpected arguments");
        }
        journal.best();
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}