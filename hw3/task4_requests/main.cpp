// Фильтр заявок в деканат. Команды: add id course priority, print,
// filter_course c, sort_priority, quit.
//
// Своя команда: filter_priority k - оставить только заявки с priority >= k.
// Правило - лямбда с захватом k, применяется через ту же функцию KeepIf
// (std::function), что и filter_course.
//
// Пример:
//   add 1 1 5
//   add 2 2 8
//   add 3 1 3
//   filter_priority 5
//   print     -> 1:1:5 2:2:8

#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Request {
  int id;
  int course;
  int priority;
};

class IsCourse {
 public:
  explicit IsCourse(int course) : course_(course) {}

  bool operator()(const Request& request) const {
    return request.course == course_;
  }

 private:
  int course_;
};

using Args = std::vector<std::string>;

int ParseInt(const std::string& text) {
  std::istringstream in(text);
  int value;
  if (!(in >> value) || !(in >> std::ws).eof()) {
    throw std::invalid_argument("not a number");
  }
  return value;
}

void KeepIf(std::vector<Request>& requests,
            const std::function<bool(const Request&)>& keep) {
  std::erase_if(requests,
                [&keep](const Request& request) { return !keep(request); });
}

void SortByPriority(std::vector<Request>& requests) {
  std::stable_sort(requests.begin(), requests.end(),
                   [](const Request& a, const Request& b) {
                     return a.priority > b.priority;
                   });
}

void Print(const std::vector<Request>& requests) {
  if (requests.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (size_t i = 0; i < requests.size(); ++i) {
    if (i > 0) {
      std::cout << " ";
    }
    std::cout << requests[i].id << ":" << requests[i].course << ":"
              << requests[i].priority;
  }
  std::cout << "\n";
}

void Execute(const Args& args, std::vector<Request>& requests) {
  const std::string& command = args[0];
  if (command == "add" && args.size() == 4) {
    requests.push_back(
        {ParseInt(args[1]), ParseInt(args[2]), ParseInt(args[3])});
  } else if (command == "print" && args.size() == 1) {
    Print(requests);
  } else if (command == "filter_course" && args.size() == 2) {
    KeepIf(requests, IsCourse(ParseInt(args[1])));
  } else if (command == "sort_priority" && args.size() == 1) {
    SortByPriority(requests);
  } else if (command == "filter_priority" && args.size() == 2) {
    int k = ParseInt(args[1]);
    KeepIf(requests,
           [k](const Request& request) { return request.priority >= k; });
  } else {
    throw std::invalid_argument("unknown command");
  }
}

int main() {
  std::vector<Request> requests;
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
      Execute(args, requests);
    } catch (const std::exception&) {
      std::cout << "error\n";
    }
  }
  return 0;
}
