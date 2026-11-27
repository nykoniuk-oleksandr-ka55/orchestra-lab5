#ifndef ORCHESTRA_INVITED_MUSICIAN_CLASS_H
#define ORCHESTRA_INVITED_MUSICIAN_CLASS_H

#include "musician.h"
#include <string>

// Фабричний метод: ConcreteProduct (створює InvitedMusicianFactory).
class InvitedMusician : public Musician {
private:
    double performance_fee;
public:
    InvitedMusician(int id, const std::string& name, const std::string& surname,
                   Group instrument_group, double fee):
        Musician(id, name, surname, instrument_group),
        performance_fee(fee) {}

    double GetFee() const override;
};

#endif // ORCHESTRA_INVITED_MUSICIAN_CLASS_H
