// RAII-страж принтера в лаборатории. PrinterGuard захватывает принтер в
// конструкторе (acquired <name>) и освобождает в деструкторе (released
// <name>). Сколько захватов сейчас активно, хранит статический счётчик busy_.
// После выхода из блока по нему проверяем, что принтер свободен: free, иначе
// busy:N.
//
// Своё расширение: метод renew() переподключает принтер, если он завис:
// отпускает его и сразу захватывает заново. Освобождение идёт через ту же
// функцию release(), что и в деструкторе, а она отпускает принтер только если
// он захвачен, поэтому двойного released не бывает. Третий сценарий в main
// показывает renew().
//
// Как в выводе видно, что RAII сработал при исключении: во втором сценарии
// released lab-printer печатается раньше error: simulated failure. Значит,
// деструктор вызвался при раскрутке стека ещё до catch. После catch
// печатается free.

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>

class PrinterGuard {
 public:
  explicit PrinterGuard(std::string name) : name_(std::move(name)) {
    acquire();
  }

  ~PrinterGuard() { release(); }

  PrinterGuard(const PrinterGuard&) = delete;
  PrinterGuard& operator=(const PrinterGuard&) = delete;

  void use() const {
    if (acquired_) {
      std::cout << "using " << name_ << "\n";
    }
  }

  void renew() {
    release();
    acquire();
  }

  static int busy() { return busy_; }

 private:
  void acquire() {
    acquired_ = true;
    ++busy_;
    std::cout << "acquired " << name_ << "\n";
  }

  void release() {
    if (!acquired_) {
      return;
    }
    acquired_ = false;
    --busy_;
    std::cout << "released " << name_ << "\n";
  }

  std::string name_;
  bool acquired_ = false;
  static inline int busy_ = 0;
};

void PrintState() {
  if (PrinterGuard::busy() == 0) {
    std::cout << "free\n";
  } else {
    std::cout << "busy:" << PrinterGuard::busy() << "\n";
  }
}

int main() {
  {
    PrinterGuard printer("lab-printer");
    printer.use();
  }
  PrintState();

  try {
    PrinterGuard printer("lab-printer");
    throw std::runtime_error("simulated failure");
  } catch (const std::exception& e) {
    std::cout << "error: " << e.what() << "\n";
  }
  PrintState();

  {
    PrinterGuard printer("lab-printer");
    printer.renew();
    printer.use();
  }
  PrintState();
  return 0;
}
