#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RefluxByoaSubsystem.generated.h"

UCLASS()
class REFLUXRECOMP_API URefluxByoaSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintPure, Category = "BYOA")
    bool IsByoaVerified() const { return bByoaVerified; }

    UFUNCTION(BlueprintPure, Category = "BYOA")
    FString GetByoaAssetRoot() const { return AssetRootPath; }

    UFUNCTION(BlueprintPure, Category = "BYOA")
    FString GetByoaErrorMessage() const { return ErrorMessage; }

    UFUNCTION(BlueprintCallable, Category = "BYOA")
    bool RevalidateByoa();

private:
    FString ResolveAssetRoot() const;

    bool bByoaVerified = false;
    FString AssetRootPath;
    FString ErrorMessage;
};
