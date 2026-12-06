//Моделируемый ресурс - слот принтера (PrinterGuard) и счётчик его активных захватов.
//Своё расширение -  метод rename(const std::string& newName), который безопасно меняет
//имя ресурса, если страж сейчас владеет им, не нарушая инвариант RAII и освобождение в деструкторе.
//Как видно по выводу при исключении: внутри try выбрасывается исключение, при раскрутке стека
//автоматически вызывается деструктор ~PrinterGuard(), который печатает "released <name>" и сбрасывает
//счётчик занятости до входа в блок catch и печати "error: ...". После catch счётчик равен 0 и 
//выводится "free".

#include <iostream>
#include <stdexcept>
#include <string>

class PrinterGuard {
private:
  std::string name_;
  bool ownsResource_ = false;
  static inline int activeCount_ = 0;

  void release() noexcept {
    if (ownsResource_) {
      ownsResource_ = false;
      if (activeCount_ > 0) {
        --activeCount_;
      }
      std::cout << "released " << name_ << "\n";
    }
  }

public:
  explicit PrinterGuard(std::string name)
      : name_(std::move(name)), ownsResource_(true) {
    ++activeCount_;
    std::cout << "acquired " << name_ << "\n";
  }

  ~PrinterGuard() {
    release();
  }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;
  PrinterGuard(PrinterGuard&&) = delete;
  PrinterGuard& operator=(PrinterGuard&&) = delete;

  void use() const {
    if (ownsResource_) {
      std::cout << "using " << name_ << "\n";
    }
  }

  void rename(const std::string& newName) {
    if (ownsResource_ && !newName.empty()) {
      name_ = newName;
    }
  }

  static bool isFree() noexcept {
    return activeCount_ == 0;
  }

  static int busyCount() noexcept {
    return activeCount_;
  }
};

void printResourceState() {
  if (PrinterGuard::isFree()) {
    std::cout << "free\n";
  } else {
    std::cout << "busy:" << PrinterGuard::busyCount() << "\n";
  }
}

int main() {
  {
    PrinterGuard guard("lab-printer");
    guard.use();
    guard.rename("lab-printer-2");
    guard.use();
  }
  printResourceState();

  try {
    {
      PrinterGuard guard("lab-printer");
      guard.use();
      throw std::runtime_error("simulated failure");
    }
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << "\n";
  }
  printResourceState();
  return 0;
}