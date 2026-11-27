#include "musician.h"
#include <utility>

Musician::Musician(int id, std::string  name, const std::string& surname,
                   Group instrument_group)
    : id_(id),
      name_(std::move(name)),
      surname_(surname),
      instrument_group_(instrument_group) {}

int Musician::GetID() const { return id_; }

const std::string& Musician::GetName() const { return name_; }

const std::string& Musician::GetSurname() const { return surname_; }

Group Musician::GetGroup() const { return instrument_group_; }