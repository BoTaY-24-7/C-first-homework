//Добавил функцию filterBiggerPriority, которая оставляет в векторе только
//те заявки, в которых значение приоритета больше, чем поданное на вход. Работает
//по аналогии с функцией filterCourse, только внутри неё общая функция filterForAll,
//(выполняющая фильтрацию в соответствии с поданной в неё лямбда функцией, которая с
//с помощью std::function приводится к общему типу) получает лямбда функцию,
//проверяющую соответственноЮ является ли приоритет в заявке больше захваченного.

#include <iostream>
#include <functional>
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>

struct Request {
  int id;
  int course;
  int priority;
};

std::ostream& operator<<(std::ostream& os, const Request& r) {
  os << r.id << ":" << r.course << ":" << r.priority;
  return os;
}

class IsCourse {
private:
  int targetCourse_;
public:
  explicit IsCourse(int targetCourse) : targetCourse_(targetCourse) {}

  bool operator()(const Request& r) const {
    return r.course == targetCourse_;
  }
};

void print(const std::vector<Request>& Reqs) {
  if (Reqs.size() == 0) {
    std::cout << "(empty)";
  } else {
    for (size_t i = 0; i < Reqs.size(); ++i) {
      std::cout << Reqs[i];
      if (i < Reqs.size() - 1) {
        std::cout << " ";
      }
    }
  }
  std::cout << "\n";
}

void sortPriority(std::vector<Request>& Reqs) {
  std::sort(
    Reqs.begin(), 
    Reqs.end(), 
    [](const Request& a, const Request& b) { return a.priority > b.priority; }
  );
}

void filterForAll(std::vector<Request>& Reqs,
                       const std::function<bool(const Request&)>& keepPred) {
  auto newEnd = std::remove_if(
      Reqs.begin(),
      Reqs.end(),
      [&keepPred](const Request& r) { return !keepPred(r); });
  Reqs.erase(newEnd, Reqs.end());
}

void filterCourse(std::vector<Request>& Reqs, int course) {
  IsCourse pred(course);
  filterForAll(Reqs, pred);
}

void filterBiggerPriority(std::vector<Request>& Reqs, int k) {
  filterForAll(Reqs, [k](const Request& r) { return r.priority > k; });
}

int main() {
  std::string line;
  std::vector<Request> Reqs;
  while (std::getline(std::cin, line)) {
    std::istringstream iss(line);
    std::string cmd;
    if (!(iss >> cmd)) {
      continue;
    }
    if (cmd == "quit") {
      break;
    } else if (cmd == "add") {
      int id;
      int course;
      int priority;
      if (iss >> id >> course >> priority) {
        Reqs.push_back({id, course, priority});
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "print") {
      print(Reqs);
    } else if (cmd == "sort_priority") {
      sortPriority(Reqs);
    } else if (cmd == "filter_course") {
      int course;
      if (iss >> course) {
        filterCourse(Reqs, course);
      } else {
        std::cout << "error\n";
      }
    } else if (cmd == "filter_priority") {
      int k;
      if (iss >> k) {
        filterBiggerPriority(Reqs, k);
      } else {
        std::cout << "error\n";
      }
    } else {
      std::cout << "error\n";
    }
  }
  return 0;
}