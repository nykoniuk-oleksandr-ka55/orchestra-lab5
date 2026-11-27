#include "orchestra.h"
#include "musician.h"
#include "performance.h"

int Orchestra::GiveNextID() const {
       if (orchestra.empty()) { return 1; }
       int max_id = 0;
       for (const auto& i : orchestra) {
           if (i->GetID() > max_id) { max_id = i->GetID(); }
       }
       return max_id + 1;
}

void Orchestra::AddMusician(const std::shared_ptr<Musician>& musician) {
    orchestra.push_back(musician);
}

const std::list<std::shared_ptr<Musician>>& Orchestra::GetMusicians() const {
    return orchestra;
}

std::shared_ptr<Musician> Orchestra::FindMusician(int id) const {
   for (const auto& musician : orchestra) {
       if (musician && musician->GetID() == id) {
           return musician;
       }
   }
   return nullptr;
}

Performance Orchestra::CreatePerformance(const std::string &date, const std::vector<int> &ids) const {
    std::vector<std::shared_ptr<Musician>> selected;
    for (auto i : ids) {
        auto musician = FindMusician(i);
        if (musician) {
            selected.push_back(musician);
        }
    }
    return Performance(date, selected);
}
