// Буфер черновика курсовой. Draft сам владеет буфером char* (data_, size_,
// capacity_).
//
// copy-and-swap - Draft& operator=(const Draft& other): делаем временную
// копию other и меняемся с ней содержимым через swap. Старый буфер уходит во
// временный объект и освобождается в его деструкторе. copy a a работает само
// собой: копия a, обмен, содержимое то же самое.
//
// move-and-swap - Draft& operator=(Draft&& other): конструктором перемещения
// забираем буфер other во временный объект (other становится пустым), затем
// swap с ним. Наш старый буфер удаляется вместе с временным объектом.
//
// move a a: содержимое остаётся как было. Временный объект сначала забирает
// буфер у a (a пустеет), потом swap возвращает его обратно в a. После этого
// append a text дописывает текст к прежнему.
//
// После обычного move b a источник a пустой (data_ == nullptr, size_ == 0):
// show a печатает (empty), append a More начинает новый текст.

#include <algorithm>
#include <cstring>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class Draft {
 public:
  Draft() = default;

  ~Draft() { delete[] data_; }

  Draft(const Draft& other)
      : data_(other.size_ > 0 ? new char[other.size_] : nullptr),
        size_(other.size_),
        capacity_(other.size_) {
    std::copy(other.data_, other.data_ + other.size_, data_);
  }

  Draft(Draft&& other) noexcept
      : data_(std::exchange(other.data_, nullptr)),
        size_(std::exchange(other.size_, 0)),
        capacity_(std::exchange(other.capacity_, 0)) {}

  Draft& operator=(const Draft& other) {
    Draft copy(other);
    swap(copy);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft temp(std::move(other));
    swap(temp);
    return *this;
  }

  void swap(Draft& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void append(const char* s) {
    size_t length = std::strlen(s);
    if (size_ + length > capacity_) {
      size_t new_capacity = std::max(capacity_ * 2, size_ + length);
      char* new_data = new char[new_capacity];
      std::copy(data_, data_ + size_, new_data);
      delete[] data_;
      data_ = new_data;
      capacity_ = new_capacity;
    }
    std::copy(s, s + length, data_ + size_);
    size_ += length;
  }

  void append(const std::string& s) { append(s.c_str()); }

  void clear() { size_ = 0; }

  friend std::ostream& operator<<(std::ostream& os, const Draft& draft) {
    if (draft.size_ == 0) {
      return os << "(empty)";
    }
    return os.write(draft.data_, static_cast<std::streamsize>(draft.size_));
  }

 private:
  char* data_ = nullptr;
  size_t size_ = 0;
  size_t capacity_ = 0;
};

using Drafts = std::map<std::string, Draft>;
using Args = std::vector<std::string>;

void Execute(const Args& args, Drafts& drafts) {
  const std::string& command = args[0];
  if (command == "new" && args.size() == 2) {
    drafts[args[1]].clear();
  } else if (command == "append" && args.size() == 3) {
    drafts.at(args[1]).append(args[2]);
  } else if (command == "copy" && args.size() == 3) {
    drafts.at(args[1]) = drafts.at(args[2]);
  } else if (command == "move" && args.size() == 3) {
    drafts.at(args[1]) = std::move(drafts.at(args[2]));
  } else if (command == "show" && args.size() == 2) {
    std::cout << drafts.at(args[1]) << "\n";
  } else {
    throw std::invalid_argument("unknown command");
  }
}

int main() {
  Drafts drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    std::istringstream in(line);
    Args args;
    for (std::string word; in >> word;) {
      args.push_back(word);
    }
    if (args.empty()) {
      continue;
    }
    if (args[0] == "quit") {
      break;
    }
    try {
      Execute(args, drafts);
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
