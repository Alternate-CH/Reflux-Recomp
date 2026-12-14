#include "RefluxByoaSubsystem.h"

#include "HAL/PlatformFileManager.h"
#include "Misc/Paths.h"

void URefluxByoaSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    RevalidateByoa();
}

FString URefluxByoaSubsystem::ResolveAssetRoot() const
{
#if PLATFORM_ANDROID
    // Resolves to /sdcard/Android/data/com.refluxrecomp.byoa/files/extracted
    return FPaths::Combine(FPaths::ProjectPersistentDownloadDir(), TEXT("extracted"));
#else
    return FPaths::Combine(FPaths::ProjectDir(), TEXT("extracted"));
#endif
}

bool URefluxByoaSubsystem::RevalidateByoa()
{
    AssetRootPath = ResolveAssetRoot();
    IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();

    if (!PlatformFile.DirectoryExists(*AssetRootPath))
    {
        bByoaVerified = false;
        ErrorMessage = FString::Printf(
            TEXT("BYOA assets folder not found at:\n%s\n\nCopy your extracted game files there to play."),
            *AssetRootPath
        );
        UE_LOG(LogTemp, Error, TEXT("%s"), *ErrorMessage);
        return false;
    }

    const FString ManifestPath = FPaths::Combine(AssetRootPath, TEXT("manifest.json"));
    if (!PlatformFile.FileExists(*ManifestPath))
    {
        bByoaVerified = false;
        ErrorMessage = FString::Printf(
            TEXT("Missing manifest.json at:\n%s\n\nRun the PC BYOA extractor first."),
            *ManifestPath
        );
        UE_LOG(LogTemp, Error, TEXT("%s"), *ErrorMessage);
        return false;
    }

    bByoaVerified = true;
    ErrorMessage.Empty();
    UE_LOG(LogTemp, Log, TEXT("BYOA gate passed: %s"), *AssetRootPath);
    return true;
}
