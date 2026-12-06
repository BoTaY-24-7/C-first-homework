//Реализация copy-and-swap — в Draft::operator=(const Draft& other) (через временную копию 
//Draft temp(other) и swap(temp)), move-and-swap — в Draft::operator=(Draft&& other) noexcept
//(через временный перемещённый объект Draft tempDraft(std::move(other)) и swap(tempDraft)).
//При move a a: tempDraft забирает ресурсы a, а swap(tempDraft) возвращает их обратно в a — 
//объект остаётся валидным, сохраняет своё текущее содержимое и допускает дальнейший append a text.

#include <iostream>
#include <vector>
#include <utility>
#include <cstring>
#include <algorithm>
#include <string>
#include <map>
#include <sstream>

class Draft {
private:
  char* data_;
  size_t size_;
  size_t capacity_;
public:
  Draft() : data_(nullptr), size_(0), capacity_(0) {}
  void swap(Draft& other) noexcept {
    std::swap(this->data_, other.data_);
    std::swap(this->size_, other.size_);
    std::swap(this->capacity_, other.capacity_);
  }

  Draft(const Draft& other) {
    if (other.size_ == 0 || other.data_ == nullptr) {
      size_ = 0;
      data_ = nullptr;
      capacity_ = 0;
    } else {
      size_ = other.size_;
      capacity_ = other.capacity_;
      data_ = new char[capacity_];
      std::memcpy(data_, other.data_, size_ + 1);
    }
  }

  Draft(Draft&& other) noexcept
    : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  Draft& operator=(const Draft& other) {
    Draft temp(other);
    swap(temp);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft tempDraft(std::move(other));
    swap(tempDraft);
    return *this;
  }

  ~Draft() {
    delete[] data_;
  }

  void append(const char* s) {
    if (s == nullptr) {
      return;
    }
    std::size_t add_len = std::strlen(s);
    if (add_len == 0) {
      return;
    }
    std::size_t need_cap = size_ + add_len + 1;
    if (need_cap > capacity_) {
      std::size_t new_cap = std::max(capacity_ * 2, need_cap);
      char* new_data = new char[new_cap];
      if (data_ != nullptr && size_ > 0) {
        std::memcpy(new_data, data_, size_ + 1);
      }
      delete[] data_;
      data_ = new_data;
      capacity_ = new_cap;
    }
    std::memcpy(data_ + size_, s, add_len + 1);
    size_ += add_len;
  }

  void append(const std::string& s) {
    append(s.c_str());
  }

  void clear() {
    delete[] data_;
    data_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size_ == 0) {
      os << "(empty)";
    } else {
      os << d.data_;
    }
    return os;
  }
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) {
      continue;
    }

    if (cmd == "quit") {
      break;
    } else if (cmd == "new") {
      std::string name;
      if (iss >> name) {
        drafts[name] = Draft();
      }
    } else if (cmd == "append") {
      std::string name, text;
      if (iss >> name >> text) {
        auto it = drafts.find(name);
        if (it != drafts.end()) {
          it->second.append(text);
        }
      }
    } else if (cmd == "copy") {
      std::string dst, src;
      if (iss >> dst >> src) {
        auto it_dst = drafts.find(dst);
        auto it_src = drafts.find(src);
        if (it_dst != drafts.end() && it_src != drafts.end()) {
          it_dst->second = it_src->second;
        }
      }
    } else if (cmd == "move") {
      std::string dst, src;
      if (iss >> dst >> src) {
        auto it_dst = drafts.find(dst);
        auto it_src = drafts.find(src);
        if (it_dst != drafts.end() && it_src != drafts.end()) {
          it_dst->second = std::move(it_src->second);
        }
      }
    } else if (cmd == "show") {
      std::string name;
      if (iss >> name) {
        auto it = drafts.find(name);
        if (it != drafts.end()) {
          std::cout << it->second << "\n";
        }
      }
    }
  }

  return 0;
}