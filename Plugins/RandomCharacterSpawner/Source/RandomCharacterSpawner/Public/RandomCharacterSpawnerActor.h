#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RandomCharacterSpawnerActor.generated.h"

USTRUCT(BlueprintType)
struct FWeightedCharacterEntry
{
    GENERATED_BODY()

    // Character class to spawn
    UPROPERTY(EditAnywhere, Category = "WeightedEntry")
    TSubclassOf<ACharacter> CharacterClass;

    // Weight for selection. Zero or negative -> ignored.
    UPROPERTY(EditAnywhere, Category = "WeightedEntry", meta = (ClampMin = "0.0"))
    float Weight = 1.0f;
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class RANDOMCHARACTERSPAWNER_API ARandomCharacterSpawnerActor : public AActor
{
    GENERATED_BODY()

public:
    ARandomCharacterSpawnerActor();

protected:
    virtual void BeginPlay() override;

public:
    // Basic unweighted list of character classes
    UPROPERTY(EditAnywhere, Category = "Spawner", meta = (DisplayName = "Character Classes (Unweighted)"))
    TArray<TSubclassOf<ACharacter>> CharacterClasses;

    // Optional weighted list. If this array has entries, the plugin will use it instead of CharacterClasses.
    UPROPERTY(EditAnywhere, Category = "Spawner", meta = (DisplayName = "Weighted Character Pool"))
    TArray<FWeightedCharacterEntry> WeightedCharacterPool;

    // Spawn automatically on BeginPlay
    UPROPERTY(EditAnywhere, Category = "Spawner")
    bool bSpawnOnBeginPlay;

    // Number of characters to spawn when spawn is triggered
    UPROPERTY(EditAnywhere, Category = "Spawner", meta = (ClampMin = "1"))
    int32 SpawnCount;

    // Random spawn radius around this actor's location (XY only)
    UPROPERTY(EditAnywhere, Category = "Spawner", meta = (ClampMin = "0.0"))
    float SpawnRadius;

    // Spawn with this rotation offset
    UPROPERTY(EditAnywhere, Category = "Spawner")
    FRotator SpawnRotationOffset;

    // Spawns one random character (callable from Blueprints and C++)
    UFUNCTION(BlueprintCallable, Category = "Spawner")
    void SpawnRandomCharacter();

    // Spawns N random characters (callable)
    UFUNCTION(BlueprintCallable, Category = "Spawner")
    void SpawnRandomCharacters(int32 Count);

private:
    // Helper: get a random character class (honors weighted pool when provided)
    TSubclassOf<ACharacter> PickRandomCharacterClass() const;
};
