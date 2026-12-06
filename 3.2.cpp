// Добавил свой метод swap_parts() в класс Pair, который меняет местами
// элементы пары и возвращает изменённую пару.
// Написал концепт (PairConcept), который проверяет тип T на возможность
// вывода через std::cout и возможность проверки равенства. Например, при 
// typename T = std::vector<int> requires выведет false и программа
// выдаст ошибку на этапе компиляции.

#include <iostream>
#include <concepts>
#include <string>
#include <sstream>
#include <vector>
#include <exception>

template<typename T>
concept PairConcept = requires(std::ostream& os, const T& a, const T& b) {
  os << a;
  a == b;
};

template<PairConcept T1, PairConcept T2>
class Pair {
private:
  T1 first_;
  T2 second_;
public:
  Pair(const T1& first, const T2& second)
    : first_(first), second_(second) {}

  const T1& first() const { return first_; }
  const T2& second() const { return second_; }

  bool operator==(const Pair& other) const {
    return (first_ == other.first_ && second_ == other.second_);
  }
  friend std::ostream& operator<<(std::ostream& os, const Pair& p) {
    os << "(" << p.first_ << ", " << p.second_ << ")";
  return os;
  }
  Pair<T2, T1> swap_parts() const {
    return Pair<T2, T1>(second_, first_);
  }
};

int main() {
  std::vector<Pair<int, std::string>> courses;
  std::vector<Pair<std::string, int>> rooms;
  std::string line;

  while (std::getline(std::cin, line)) {
    std::istringstream iss(line);
    std::string cmdp1;
    std::string cmdp2;
    try {
      if (!(iss >> cmdp1)) {
        continue;
      }
      if (cmdp1 == "quit") {
        if (iss >> cmdp2) {
          std::cout << "error\n";
          continue;
        } else {
          break;
        }
      }
      if (!(iss >> cmdp2)) {
        throw std::exception();
      }

      if (cmdp1 == "put" && cmdp2 == "room") {
        std::string name;
        int aud;
        if (!(iss >> name >> aud)) {
          throw std::exception();
        }
        rooms.push_back(Pair<std::string, int>(name, aud));
      } else if (cmdp1 == "put" && cmdp2 == "course") {
        int slot;
        std::string title;
        if (!(iss >> slot >> title)) {
          throw std::exception();
        }
        courses.push_back(Pair<int, std::string>(slot, title));
      } else if (cmdp1 == "print" && cmdp2 == "room") {
        if (rooms.size() == 0) {
          std::cout << "\n";
        }
        for (int i = 0; i < rooms.size(); ++i) {
          std::cout << rooms[i];
          if (i != rooms.size() - 1) {
            std::cout << " ";
          } else {
            std::cout << "\n";
          }
        }
      } else if (cmdp1 == "print" && cmdp2 == "course") {
        if (courses.size() == 0) {
          std::cout << "\n";
        }
        for (int i = 0; i < courses.size(); ++i) {
          std::cout << courses[i];
          if (i != courses.size() - 1) {
            std::cout << " ";
          } else {
            std::cout << "\n";
          }
        }
      } else if (cmdp1 == "eq" && cmdp2 == "room") {
        int id1;
        int id2;
        if (!(iss >> id1 >> id2)) {
          throw std::exception();
        }
        if (id1 < 0 || id2 < 0 || id1 >= rooms.size() || id2 >= rooms.size()) {
          throw std::exception();
        }
        std::cout << (rooms[id1] == rooms[id2] ? "equal" : "not equal") << "\n";
      } else if (cmdp1 == "eq" && cmdp2 == "course") {
        int id1;
        int id2;
        if (!(iss >> id1 >> id2)) {
          throw std::exception();
        }
        if (id1 < 0 || id2 < 0 || id1 >= courses.size() || id2 >= courses.size()) {
          throw std::exception();
        }
        std::cout << (courses[id1] == courses[id2] ? "equal" : "not equal") << "\n";
      } else if (cmdp1 == "find" && cmdp2 == "room") {
        std::string name;
        if (!(iss >> name)) {
          throw std::exception();
        }
        bool flag = false;
        for (int i = 0; i < rooms.size(); ++i) {
          if (rooms[i].first() == name) {
            std::cout << rooms[i] << "\n";
            flag = true;
            break;
          }
        }
        if (flag == false) {
          throw std::exception();
        }
      } else {
        throw std::exception();
      }
      std::string extra;
      if (iss >> extra) {
        throw std::exception();
      }
    } catch (const std::exception& e) {
      std::cout << "error\n";
    }
  }
}