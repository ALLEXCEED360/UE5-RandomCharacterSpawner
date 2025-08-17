#include "RandomCharacterSpawnerActor.h"
#include "Engine/World.h"
#include "GameFramework/Character.h"
#include "Math/UnrealMathUtility.h"
#include "Engine/EngineTypes.h"

ARandomCharacterSpawnerActor::ARandomCharacterSpawnerActor()
{
    PrimaryActorTick.bCanEverTick = false;

    bSpawnOnBeginPlay = true;
    SpawnCount = 1;
    SpawnRadius = 300.f;
    SpawnRotationOffset = FRotator::ZeroRotator;
}

void ARandomCharacterSpawnerActor::BeginPlay()
{
    Super::BeginPlay();

    if (bSpawnOnBeginPlay)
    {
        SpawnRandomCharacters(SpawnCount);
    }
}

TSubclassOf<ACharacter> ARandomCharacterSpawnerActor::PickRandomCharacterClass() const
{
    // Use weighted pool if it has at least one valid entry with positive weight
    float TotalWeight = 0.f;
    for (const FWeightedCharacterEntry& Entry : WeightedCharacterPool)
    {
        if (Entry.CharacterClass && Entry.Weight > 0.f)
        {
            TotalWeight += Entry.Weight;
        }
    }

    if (TotalWeight > 0.f)
    {
        float Rand = FMath::FRandRange(0.0f, TotalWeight);
        float Accum = 0.f;
        for (const FWeightedCharacterEntry& Entry : WeightedCharacterPool)
        {
            if (!Entry.CharacterClass || Entry.Weight <= 0.f) continue;
            Accum += Entry.Weight;
            if (Rand <= Accum)
            {
                return Entry.CharacterClass;
            }
        }
    }

    // Fallback: unweighted selection from CharacterClasses
    if (CharacterClasses.Num() > 0)
    {
        int32 Index = FMath::RandRange(0, CharacterClasses.Num() - 1);
        return CharacterClasses.IsValidIndex(Index) ? CharacterClasses[Index] : nullptr;
    }

    // Nothing available
    return nullptr;
}

void ARandomCharacterSpawnerActor::SpawnRandomCharacter()
{
    TSubclassOf<ACharacter> ChosenClass = PickRandomCharacterClass();
    if (!ChosenClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("[Spawner] No valid class found to spawn."));
        return;
    }

    UWorld* World = GetWorld();
    if (!World)
    {
        UE_LOG(LogTemp, Warning, TEXT("[Spawner] GetWorld() returned null."));
        return;
    }

    FVector SpawnLocation = GetActorLocation();

    if (SpawnRadius > 0.f)
    {
        const float X = FMath::FRandRange(-SpawnRadius, SpawnRadius);
        const float Y = FMath::FRandRange(-SpawnRadius, SpawnRadius);
        SpawnLocation += FVector(X, Y, 0.0f);
    }

    FRotator SpawnRotation = GetActorRotation() + SpawnRotationOffset;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

    ACharacter* Spawned = World->SpawnActor<ACharacter>(ChosenClass, SpawnLocation, SpawnRotation, SpawnParams);

    if (Spawned)
    {
        UE_LOG(LogTemp, Log, TEXT("[Spawner] Spawned class: %s at (X=%.0f Y=%.0f Z=%.0f)"), *ChosenClass->GetName(),
            SpawnLocation.X, SpawnLocation.Y, SpawnLocation.Z);

        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green,
                FString::Printf(TEXT("Spawned: %s"), *Spawned->GetName()));
        }
    }
    else
    {
        UE_LOG(LogTemp, Warning, TEXT("[Spawner] Failed to spawn actor of class %s"), *ChosenClass->GetName());
    }
}


void ARandomCharacterSpawnerActor::SpawnRandomCharacters(int32 Count)
{
    if (Count <= 0) return;
    for (int32 i = 0; i < Count; ++i)
    {
        SpawnRandomCharacter();
    }
}
