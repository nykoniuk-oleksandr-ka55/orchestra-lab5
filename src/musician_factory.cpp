#include "musician_factory.h"

#include <map>

#include "concertmaster.h"
#include "invited_musician.h"
#include "permanent_musician.h"

const MusicianFactory* MusicianFactory::ForKind(const std::string& kind) {
  // Таблиця замість ланцюжка if-else: новий тип музиканта =
  // новий клас фабрики + один рядок тут.
  static const PermanentMusicianFactory kPermanentFactory;
  static const InvitedMusicianFactory kInvitedFactory;
  static const ConcertmasterFactory kConcertmasterFactory;
  static const std::map<std::string, const MusicianFactory*> kFactories = {
      {"permanent", &kPermanentFactory},
      {"invited", &kInvitedFactory},
      {"concertmaster", &kConcertmasterFactory}};

  auto it = kFactories.find(kind);
  if (it == kFactories.end()) {
    return nullptr;
  }
  return it->second;
}

std::shared_ptr<Musician> PermanentMusicianFactory::CreateMusician(
    const MusicianData& data) const {
  return std::make_shared<PermanentMusician>(data.id, data.name, data.surname,
                                             data.group, data.pay);
}

std::shared_ptr<Musician> InvitedMusicianFactory::CreateMusician(
    const MusicianData& data) const {
  return std::make_shared<InvitedMusician>(data.id, data.name, data.surname,
                                           data.group, data.pay);
}

std::shared_ptr<Musician> ConcertmasterFactory::CreateMusician(
    const MusicianData& data) const {
  return std::make_shared<Concertmaster>(data.id, data.name, data.surname,
                                         data.group, data.pay, data.bonus);
}
