// RandomCharacterSpawnerModule.cpp
#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FRandomCharacterSpawnerModule : public IModuleInterface
{
public:
    virtual void StartupModule() override {}
    virtual void ShutdownModule() override {}
};

IMPLEMENT_MODULE(FRandomCharacterSpawnerModule, RandomCharacterSpawner)
