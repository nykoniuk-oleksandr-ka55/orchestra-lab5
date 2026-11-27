#ifndef ORCHESTRA_FILE_MANAGER_H
#define ORCHESTRA_FILE_MANAGER_H

#include <list>
#include <memory>
#include <string>
#include "musician.h"

class Performance;

// Клієнт фабричного методу: створює музикантів з файлу через MusicianFactory.
class FileManager {
 public:
  explicit FileManager(const std::string& file_name);

  std::list<std::shared_ptr<Musician>> ReadMusicians() const;
  void SaveMusician(const Musician& musician) const;

 private:
  std::string file_name_;
};

#endif  // ORCHESTRA_FILE_MANAGER_H
