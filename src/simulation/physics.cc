// User interface.
#include "geometry.h"
#include "physics.h"
// fmt library.
#include <fmt/core.h>
// Geant4 interface.
#include "G4EmCalculator.hh"
#include "G4EmDNAPhysics.hh"
#include "G4EmLivermorePhysics.hh"
#include "G4EmStandardPhysics.hh"
#include "G4EmStandardPhysics_option1.hh"
#include "G4EmStandardPhysics_option2.hh"
#include "G4EmStandardPhysics_option3.hh"
#include "G4EmStandardPhysics_option4.hh"
#include "G4EmPenelopePhysics.hh"
#include "G4HadronicProcessStore.hh"
#include "G4HadronPhysicsFTFP_BERT.hh"
#include "G4HadronPhysicsFTFP_BERT_HP.hh"
#include "G4HadronPhysicsQGSP_BERT.hh"
#include "G4HadronPhysicsQGSP_BERT_HP.hh"
#include "G4HadronPhysicsQGSP_BIC.hh"
#include "G4HadronPhysicsQGSP_BIC_HP.hh"
#include "G4NuclearLevelData.hh"
#include "G4ProcessTable.hh"
#include "G4RunManager.hh"
#include "G4StateManager.hh"
#include "G4UImanager.hh"


void PhysicsImpl::ConstructParticle() {
    if (this->decayPhysics) {
        this->decayPhysics->ConstructParticle();
    }
    if (this->emPhysics) {
        this->emPhysics->ConstructParticle();
    }
    if (this->extraPhysics) {
        this->extraPhysics->ConstructParticle();
    }
    if (this->hePhysics) {
        this->hePhysics->ConstructParticle();
    }
    if (this->hadPhysics) {
        this->hadPhysics->ConstructParticle();
    }
    if (this->stoppingPhysics) {
        this->stoppingPhysics->ConstructParticle();
    }
    if (this->ionPhysics) {
        this->ionPhysics->ConstructParticle();
    }
}

void PhysicsImpl::ConstructProcess() {
    this->AddTransportation();
    if (this->decayPhysics) {
        this->decayPhysics->ConstructProcess();
    }
    if (this->emPhysics) {
        this->emPhysics->ConstructProcess();
    }
    if (this->extraPhysics) {
        this->extraPhysics->ConstructProcess();
    }
    if (this->hePhysics) {
        this->hePhysics->ConstructProcess();
    }
    if (this->hadPhysics) {
        this->hadPhysics->ConstructProcess();
    }
    if (this->stoppingPhysics) {
        this->stoppingPhysics->ConstructProcess();
    }
    if (this->ionPhysics) {
        this->ionPhysics->ConstructProcess();
    }
}

void PhysicsImpl::Update() {
    static bool initialised = false;
    G4EmParameters * parameters = G4EmParameters::Instance();
    auto && settings = this->settings;

    if (initialised) {
        return;
    } else {
        initialised = true;

        this->decayPhysics.reset(new G4DecayPhysics(0));

        if (settings.em_model != EmPhysicsModel::None) {
            this->extraPhysics.reset(new G4EmExtraPhysics(0));

            switch (settings.em_model) {
                case EmPhysicsModel::Dna:
                    get_material("G4_WATER"); // Required by Geant4/DNA.
                    this->emPhysics.reset(new G4EmDNAPhysics(0));
                    break;
                case EmPhysicsModel::Livermore:
                    this->emPhysics.reset(new G4EmLivermorePhysics(0));
                    break;
                case EmPhysicsModel::None:
                    // unreachable.
                    break;
                case EmPhysicsModel::Option1:
                    this->emPhysics.reset(new G4EmStandardPhysics_option1(0));
                    break;
                case EmPhysicsModel::Option2:
                    this->emPhysics.reset(new G4EmStandardPhysics_option2(0));
                    break;
                case EmPhysicsModel::Option3:
                    this->emPhysics.reset(new G4EmStandardPhysics_option3(0));
                    break;
                case EmPhysicsModel::Option4:
                    this->emPhysics.reset(new G4EmStandardPhysics_option4(0));
                    break;
                case EmPhysicsModel::Penelope:
                    this->emPhysics.reset(new G4EmPenelopePhysics(0));
                    break;
                case EmPhysicsModel::Standard:
                    this->emPhysics.reset(new G4EmStandardPhysics(0));
                    break;
            }
        }
        parameters->SetBuildCSDARange(true);

        if (settings.had_model != HadPhysicsModel::None) {
            this->hePhysics.reset(new G4HadronElasticPhysics(0));
            this->stoppingPhysics.reset(new G4StoppingPhysics(0));
            this->ionPhysics.reset(new G4IonPhysics(0));

            switch (settings.had_model) {
                case HadPhysicsModel::FTFP_BERT:
                    this->hadPhysics.reset(new G4HadronPhysicsFTFP_BERT(0));
                    break;
                case HadPhysicsModel::FTFP_BERT_HP:
                    this->hadPhysics.reset(new G4HadronPhysicsFTFP_BERT_HP(0));
                    break;
                case HadPhysicsModel::QGSP_BERT:
                    this->hadPhysics.reset(new G4HadronPhysicsQGSP_BERT(0));
                    break;
                case HadPhysicsModel::QGSP_BERT_HP:
                    this->hadPhysics.reset(new G4HadronPhysicsQGSP_BERT_HP(0));
                    break;
                case HadPhysicsModel::QGSP_BIC:
                    this->hadPhysics.reset(new G4HadronPhysicsQGSP_BIC(0));
                    break;
                case HadPhysicsModel::QGSP_BIC_HP:
                    this->hadPhysics.reset(new G4HadronPhysicsQGSP_BIC_HP(0));
                    break;
                case HadPhysicsModel::None:
                    // unreachable.
                    break;
            }
        }

        // Disable the verbosity of shared managers.
        parameters->SetVerbose(0);
        G4HadronicProcessStore::Instance()->SetVerbose(0);
        G4NuclearLevelData::GetInstance()->GetParameters()->SetVerbose(0);
    }

    // Configure optional EM-physics (does not require a table re-build).
    if (settings.fluo) {
        parameters->SetFluo(true);
    }
    if (settings.auger) {
        parameters->SetAuger(true);
        parameters->SetAugerCascade(true);
    }
    if (settings.pixe) {
        parameters->SetPixe(true);
        if (settings.em_model == EmPhysicsModel::Penelope) {
            parameters->SetPIXEElectronCrossSectionModel("Penelope");
            parameters->SetPIXECrossSectionModel("ECPSSR_FormFactor");
        }
    }

    // Configure physics tables.
    bool modified = false;
    double value = this->settings.default_cut * CLHEP::cm;
    if (this->GetDefaultCutValue() != value) {
        if (this->isSetDefaultCutValue) {
            this->SetDefaultCutValue(value);
        } else {
            this->defaultCutValue = value;
        }
        modified = true;
    }

    if (modified) {
        auto manager = G4RunManager::GetRunManager();
        if (manager != nullptr) {
            manager->PhysicsHasBeenModified();
        }
    }
}

PhysicsImpl * PhysicsImpl::Get() {
    static PhysicsImpl * instance = new PhysicsImpl();
    return instance;
}

double get_default_cut() {
    return PhysicsImpl::Get()->Settings().default_cut;
}

void set_default_cut(double value) {
    PhysicsImpl::Get()->Settings().default_cut = value;
}

EmPhysicsModel get_em_model() {
    return PhysicsImpl::Get()->Settings().em_model;
}

void set_em_model(EmPhysicsModel model) {
    PhysicsImpl::Get()->Settings().em_model = model;
}

bool get_em_auger() {
    return PhysicsImpl::Get()->Settings().auger;
}

void set_em_auger(bool value) {
    PhysicsImpl::Get()->Settings().auger = value;
}

bool get_em_fluo() {
    return PhysicsImpl::Get()->Settings().fluo;
}

void set_em_fluo(bool value) {
    PhysicsImpl::Get()->Settings().fluo = value;
}

bool get_em_pixe() {
    return PhysicsImpl::Get()->Settings().pixe;
}

void set_em_pixe(bool value) {
    PhysicsImpl::Get()->Settings().pixe = value;
}

HadPhysicsModel get_had_model() {
    return PhysicsImpl::Get()->Settings().had_model;
}

void set_had_model(HadPhysicsModel model) {
    PhysicsImpl::Get()->Settings().had_model = model;
}

static void ensure_initialised() {
    auto state = G4StateManager::GetStateManager()->GetCurrentState();
    if (state == G4State_PreInit) {
        auto material = get_material(rust::String("G4_WATER"));
        PhysicsCalculator::DRY_WORLD_MATERIAL = material;
        dry_simulation(); // Configure / update Geant4 kernel.
    }
}

static void ensure_finalised() {
    auto state = G4StateManager::GetStateManager()->GetCurrentState();
    if (state != G4State_Idle) {
        static G4RunManager * manager = G4RunManager::GetRunManager();
        manager->RunTermination();
    }
}

void get_active_particles(rust::Vec<ParticleInfo> & particles) {
    clear_error();
    ensure_initialised();

    G4ParticleTable * table = G4ParticleTable::GetParticleTable();
    G4ParticleTable::G4PTblDicIterator * iter = table->GetIterator();

    iter->reset();
    while ((*iter)()) {
        G4ParticleDefinition * particle = iter->value();

        int pid = particle->GetPDGEncoding();
        if ((pid == 0) || particle->IsShortLived()) continue;

        G4ProcessManager * manager = particle->GetProcessManager();
        if (manager == nullptr) continue;
        G4ProcessVector * p = manager->GetProcessList();
        if (p->size() <= 1) continue;

        particles.push_back(ParticleInfo {
            rust::String(particle->GetParticleName().c_str()),
            pid
        });
    }

    ensure_finalised();
}

void get_active_processes(
    int pid,
    rust::Vec<rust::String> & processes
) {
    clear_error();
    ensure_initialised();

    G4ParticleTable * particleTable = G4ParticleTable::GetParticleTable();
    const G4ParticleDefinition * particle = particleTable->FindParticle(pid);
    if (particle == nullptr) {
        std::string msg = fmt::format("undefined pid '{}'", pid);
        set_error(ErrorType::ValueError, msg.c_str());
        ensure_finalised();
        return;
    }

    G4ProcessManager * manager = particle->GetProcessManager();
    if (manager == nullptr) {
        ensure_finalised();
        return;
    }

    G4ProcessVector * p = manager->GetProcessList();
    auto translator = ProcessTranslator::Get();
    for (size_t i = 0; i < p->size(); ++i) {
        if (manager->GetProcessActivation(i)) {
            const G4String & name = (*p)[i]->GetProcessName();
            auto nickname = translator->Translate(name);
            processes.push_back(rust::String(nickname));
        }
    }

    ensure_finalised();
}


// ============================================================================
//
// Physics calculator interface.
//
// ============================================================================

PhysicsCalculator::PhysicsCalculator(
        G4EmCalculator * calc,
        const G4ParticleDefinition * part,
        const G4Material * mat,
        const std::string proc
): emCalculator(calc), particle(part), material(mat), process(proc)
{}

PhysicsCalculator::~PhysicsCalculator() {
    // Terminate the dry run.
    static G4RunManager * manager = G4RunManager::GetRunManager();
    manager->RunTermination();

    delete this->emCalculator;
}

double PhysicsCalculator::cross_section(
    double energy, bool range_cut, double energy_cut) {
    double cs = 0.0;
    if (range_cut) {
        cs = this->emCalculator->GetCrossSectionPerVolume(
            energy * CLHEP::MeV,
            this->particle,
            this->process,
            this->material
        );
    } else {
        cs = this->emCalculator->ComputeCrossSectionPerVolume(
            energy * CLHEP::MeV,
            this->particle,
            this->process,
            this->material,
            energy_cut * CLHEP::MeV
        );
    }
    return cs * CLHEP::cm;
}

double PhysicsCalculator::energy_cut(bool default_cut, double range_cut) {
    if (default_cut) {
        range_cut = PhysicsImpl::Get()->GetDefaultCutValue();
    } else {
        range_cut *= CLHEP::cm;
    }
    double energy_cut = this->emCalculator->ComputeEnergyCutFromRangeCut(
        range_cut,
        this->particle,
        this->material
    );
    return energy_cut / CLHEP::MeV;
}

bool PhysicsCalculator::production_cuts() const {
    auto index = G4ProductionCuts::GetIndex(this->particle);
    return index >= 0;
}

double PhysicsCalculator::range(double energy, bool range_cut) {
    double r = 0.0;
    if (range_cut) {
        r = this->emCalculator->GetRange(
            energy * CLHEP::MeV,
            this->particle,
            this->material
        );
    } else {
        r = this->emCalculator->GetCSDARange(
            energy * CLHEP::MeV,
            this->particle,
            this->material
        );
    }
    return r / CLHEP::cm;
}

double PhysicsCalculator::stopping_power(
    double energy, bool range_cut, double energy_cut) {
    double s = 0.0;
    if (this->process.empty()) {
        if (range_cut) {
            s = this->emCalculator->GetDEDX(
                energy * CLHEP::MeV,
                this->particle,
                this->material
            );
        } else {
            s = this->emCalculator->ComputeTotalDEDX(
                energy * CLHEP::MeV,
                this->particle,
                this->material
            );
        }
    } else {
        s = this->emCalculator->ComputeDEDX(
            energy * CLHEP::MeV,
            this->particle,
            this->process,
            this->material,
            energy_cut
        );
    }
    return s * CLHEP::cm / CLHEP::MeV;
}

std::unique_ptr<PhysicsCalculator> create_physics_calculator(
    int pid,
    rust::String material,
    rust::Str process
) {
    clear_error();

    G4Material * mat = get_material(material);
    if (mat == nullptr) {
        std::string msg = fmt::format(
            "undefined material '{}'", std::string(material)
        );
        set_error(ErrorType::ValueError, msg.c_str());
        return nullptr;
    }

    PhysicsCalculator::DRY_WORLD_MATERIAL = mat;
    dry_simulation(); // Configure / update Geant4 kernel.

    G4ParticleTable * particleTable = G4ParticleTable::GetParticleTable();
    const G4ParticleDefinition * part = particleTable->FindParticle(pid);
    if (part == nullptr) {
        std::string msg = fmt::format("undefined pid '{}'", pid);
        set_error(ErrorType::ValueError, msg.c_str());
        return nullptr;
    }

    std::string processName = "";
    if (!process.empty()) {
        G4VProcess * proc = ProcessTranslator::Get()->FindProcess(
            std::string(process), part
        );
        if (proc == nullptr) {
            std::string msg = fmt::format(
                "undefined process '{}' for {} (pid={})",
                std::string(process),
                part->GetParticleName(),
                pid
            );
            set_error(ErrorType::ValueError, msg.c_str());
            return nullptr;
        }
        processName = proc->GetProcessName();
    }

    G4EmCalculator * calc = new G4EmCalculator;
    if (calc == nullptr) {
        set_error(
            ErrorType::Geant4Exception,
            "could not create G4EmCalculator"
        );
        return nullptr;
    }

    return std::make_unique<PhysicsCalculator>(calc, part, mat, processName);
}


// ============================================================================
//
// Processes translation rules.
//
// ============================================================================

ProcessTranslator::ProcessTranslator() {
    this->dictionary["annihil"] = "Annihilation";
    this->dictionary["compt"] = "Compton";
    this->dictionary["conv"] = "Conversion";
    this->dictionary["CoulombScat"] = "Coulomb";
    this->dictionary["eBrem"] = "Bremsstrahlung";
    this->dictionary["eIoni"] = "Ionisation";
    this->dictionary["electronNuclear"] = "Photonuclear";
    this->dictionary["hadElastic"] = "Elastic";
    this->dictionary["hBrems"] = "Bremsstrahlung";
    this->dictionary["hIoni"] = "Ionisation";
    this->dictionary["hPairProd"] = "PairProduction";
    this->dictionary["ionIoni"] = "Ionisation";
    this->dictionary["muIoni"] = "Ionisation";
    this->dictionary["muMinusCaptureAtRest"] = "Capture";
    this->dictionary["muonNuclear"] = "Photonuclear";
    this->dictionary["muPairProd"] = "PairProduction";
    this->dictionary["msc"] = "Elastic";
    this->dictionary["nCapture"] = "Capture";
    this->dictionary["neutronInelastic"] = "Inelastic";
    this->dictionary["phot"] = "Photoelectric";
    this->dictionary["protonInelastic"] = "Inelastic";
    this->dictionary["Rayl"] = "Rayleigh";
    this->dictionary["Transportation"] = "Transport";
}

const std::string & ProcessTranslator::Translate(const std::string & name) {
    try {
        return this->dictionary.at(name);
    } catch (std::out_of_range & e) {
        return name;
    }
}

G4VProcess * ProcessTranslator::FindProcess(
    const std::string & name, const G4ParticleDefinition * particle) {
    G4ProcessTable * processTable = G4ProcessTable::GetProcessTable();
    for (const auto & [g4Name, nickname] : this->dictionary) {
        if (name == nickname) {
            auto process = processTable->FindProcess(g4Name, particle);
            if (process != nullptr) {
                return process;
            }
        }
    }
    return processTable->FindProcess(name, particle);
}

ProcessTranslator * ProcessTranslator::Get() {
    static ProcessTranslator * instance = new ProcessTranslator();
    return instance;
}
