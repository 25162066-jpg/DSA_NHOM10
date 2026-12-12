#include "core/clinic_engine.h"
#include "persistence/storage.h"
#include "presentation/cli.h"
int main() {
    clinic::ClinicEngine engine;
    clinic::Storage storage;
    clinic::CLI app(engine, storage);
    app.run();
    return 0;
}
