#pragma once
#include "../core/clinic_engine.h"
#include "../persistence/storage.h"
namespace clinic {
class CLI {
public:
    CLI(ClinicEngine& engine,Storage& storage);
    void run();
private:
    ClinicEngine& engine_;
    Storage& storage_;
    void showMenu() const;
};
}
