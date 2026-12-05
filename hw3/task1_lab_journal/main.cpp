// Журнал лабораторных. Команды: add id score, undo, list, stop.
//
// Своя команда: best - напечатать запись с самым высоким баллом в формате
// id:score. Если таких записей несколько, печатается первая из них. Если
// журнал пустой, бросается StateError ("journal is empty").
//
// Пример:
//   add 1 7
//   add 2 10
//   add 3 10
//   best      -> 2:10
//   undo
//   undo
//   undo
//   best      -> error: journal is empty

#include <exception>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

class LabError : public std::exception {
 public:
  explicit LabError(const char* message) : message_(message) {}

  const char* what() const noexcept override { return message_; }

 private:
  const char* message_;
};

class ParseError : public LabError {
 public:
  using LabError::LabError;
};

class RangeError : public LabError {
 public:
  RangeError() : LabError("score out of range") {}
};

class StateError : public LabError {
 public:
  using LabError::LabError;
};

struct Record {
  int id;
  int score;
};

using Args = std::vector<std::string>;

void ExpectArgs(const Args& args, size_t count) {
  if (args.size() != count) {
    throw ParseError("wrong number of arguments");
  }
}

int ParseInt(const std::string& text) {
  std::istringstream in(text);
  int value;
  if (!(in >> value) || !(in >> std::ws).eof()) {
    throw ParseError("not a number");
  }
  return value;
}

void Add(std::vector<Record>& journal, const Args& args) {
  ExpectArgs(args, 3);
  int id = ParseInt(args[1]);
  int score = ParseInt(args[2]);
  if (score < 0 || score > 10) {
    throw RangeError();
  }
  journal.push_back({id, score});
}

void Undo(std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void List(const std::vector<Record>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
    return;
  }
  for (size_t i = 0; i < journal.size(); ++i) {
    if (i > 0) {
      std::cout << " ";
    }
    std::cout << journal[i].id << ":" << journal[i].score;
  }
  std::cout << "\n";
}

void Best(const std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError("journal is empty");
  }
  const Record* best = &journal[0];
  for (const Record& record : journal) {
    if (record.score > best->score) {
      best = &record;
    }
  }
  std::cout << best->id << ":" << best->score << "\n";
}

void Execute(std::vector<Record>& journal, const Args& args) {
  const std::string& command = args[0];
  if (command == "add") {
    Add(journal, args);
  } else if (command == "undo") {
    ExpectArgs(args, 1);
    Undo(journal);
  } else if (command == "list") {
    ExpectArgs(args, 1);
    List(journal);
  } else if (command == "best") {
    ExpectArgs(args, 1);
    Best(journal);
  } else {
    throw ParseError("unknown command");
  }
}

int main() {
  std::vector<Record> journal;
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
    if (args[0] == "stop") {
      break;
    }
    try {
      Execute(journal, args);
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << "\n";
    }
  }
  return 0;
}
