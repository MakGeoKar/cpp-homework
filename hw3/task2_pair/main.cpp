// Универсальная пара Pair<First, Second> и два журнала на ней: room
// (string -> int, студент -> аудитория) и course (int -> string, номер пары ->
// предмет).
//
// Ограничения типов:
// - концепт Printable<T>: значение типа T можно вывести в std::ostream через
//   <<. Оба типа пары обязаны быть Printable, иначе Pair не компилируется.
//   Например, Pair<std::vector<int>, int>: у std::vector нет operator<<.
// - operator== дополнительно требует (requires)
//   std::equality_comparable<First> и std::equality_comparable<Second>. Если
//   тип можно печатать, но нельзя сравнивать (например, своя структура с
//   operator<<, но без operator==), то пару создать можно, а a == b не
//   скомпилируется.
//
// Своё дополнение: метод swap_parts() возвращает новую пару с переставленными
// полями, Pair<Second, First>. Команда swap room i / swap course i печатает
// i-ю пару журнала задом наперёд:
//   put room Ivanov 239
//   swap room 0     -> (239, Ivanov)

#include <algorithm>
#include <concepts>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

template <typename T>
concept Printable = requires(std::ostream& os, const T& value) {
  { os << value } -> std::convertible_to<std::ostream&>;
};

template <Printable First, Printable Second>
class Pair {
 public:
  Pair(First f, Second s) : first(std::move(f)), second(std::move(s)) {}

  bool operator==(const Pair& other) const
    requires std::equality_comparable<First> && std::equality_comparable<Second>
  {
    return first == other.first && second == other.second;
  }

  Pair<Second, First> swap_parts() const { return {second, first}; }

  friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
    return os << "(" << pair.first << ", " << pair.second << ")";
  }

  First first;
  Second second;
};

using RoomJournal = std::vector<Pair<std::string, int>>;
using CourseJournal = std::vector<Pair<int, std::string>>;
using Args = std::vector<std::string>;

int ParseInt(const std::string& text) {
  std::istringstream in(text);
  int value;
  if (!(in >> value) || !(in >> std::ws).eof()) {
    throw std::invalid_argument("not a number");
  }
  return value;
}

template <typename P>
const P& At(const std::vector<P>& journal, const std::string& index) {
  int i = ParseInt(index);
  if (i < 0 || i >= static_cast<int>(journal.size())) {
    throw std::out_of_range("bad index");
  }
  return journal[i];
}

template <typename P>
void Print(const std::vector<P>& journal) {
  for (size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << " ";
    }
    std::cout << journal[i];
  }
  std::cout << "\n";
}

template <typename P>
void Eq(const std::vector<P>& journal, const std::string& i,
        const std::string& j) {
  std::cout << (At(journal, i) == At(journal, j) ? "equal" : "not equal")
            << "\n";
}

template <typename P>
void Swap(const std::vector<P>& journal, const std::string& i) {
  std::cout << At(journal, i).swap_parts() << "\n";
}

void Find(const RoomJournal& room, const std::string& name) {
  auto it = std::find_if(room.begin(), room.end(),
                         [&name](const Pair<std::string, int>& pair) {
                           return pair.first == name;
                         });
  if (it == room.end()) {
    throw std::invalid_argument("not found");
  }
  std::cout << *it << "\n";
}

void Execute(const Args& args, RoomJournal& room, CourseJournal& course) {
  const std::string& command = args[0];
  std::string journal = args.size() > 1 ? args[1] : "";
  if (command == "put" && journal == "room" && args.size() == 4) {
    room.emplace_back(args[2], ParseInt(args[3]));
  } else if (command == "put" && journal == "course" && args.size() == 4) {
    course.emplace_back(ParseInt(args[2]), args[3]);
  } else if (command == "print" && journal == "room" && args.size() == 2) {
    Print(room);
  } else if (command == "print" && journal == "course" && args.size() == 2) {
    Print(course);
  } else if (command == "find" && journal == "room" && args.size() == 3) {
    Find(room, args[2]);
  } else if (command == "eq" && journal == "room" && args.size() == 4) {
    Eq(room, args[2], args[3]);
  } else if (command == "eq" && journal == "course" && args.size() == 4) {
    Eq(course, args[2], args[3]);
  } else if (command == "swap" && journal == "room" && args.size() == 3) {
    Swap(room, args[2]);
  } else if (command == "swap" && journal == "course" && args.size() == 3) {
    Swap(course, args[2]);
  } else {
    throw std::invalid_argument("unknown command");
  }
}

int main() {
  RoomJournal room;
  CourseJournal course;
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
      Execute(args, room, course);
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
