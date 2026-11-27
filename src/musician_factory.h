#ifndef ORCHESTRA_MUSICIAN_FACTORY_H
#define ORCHESTRA_MUSICIAN_FACTORY_H

#include <memory>
#include <string>

#include "musician.h"
#include "musician_data.h"

// Патерн "Фабричний метод".
// Creator - абстрактна фабрика музикантів, CreateMusician - фабричний метод.
class MusicianFactory {
 public:
  virtual ~MusicianFactory() = default;

  virtual std::shared_ptr<Musician> CreateMusician(
      const MusicianData& data) const = 0;

  // Повертає фабрику за типом із файлу ("permanent", "invited",
  // "concertmaster") або nullptr, якщо тип невідомий.
  static const MusicianFactory* ForKind(const std::string& kind);
};

// Фабричний метод: ConcreteCreator - створює PermanentMusician.
class PermanentMusicianFactory : public MusicianFactory {
 public:
  std::shared_ptr<Musician> CreateMusician(
      const MusicianData& data) const override;
};

// Фабричний метод: ConcreteCreator - створює InvitedMusician.
class InvitedMusicianFactory : public MusicianFactory {
 public:
  std::shared_ptr<Musician> CreateMusician(
      const MusicianData& data) const override;
};

// Фабричний метод: ConcreteCreator - створює Concertmaster.
class ConcertmasterFactory : public MusicianFactory {
 public:
  std::shared_ptr<Musician> CreateMusician(
      const MusicianData& data) const override;
};

#endif  // ORCHESTRA_MUSICIAN_FACTORY_H
