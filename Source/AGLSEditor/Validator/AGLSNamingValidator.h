// Copyright Tristan Letourneau. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "EditorValidatorBase.h"
#include "Engine/TextureDefines.h"
#include "AGLSNamingValidator.generated.h"


USTRUCT()
struct FTextureSuffixRule
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, Category = "SuffixRule")
	FString Suffix;

	UPROPERTY(EditAnywhere, Category = "SuffixRule")
	TEnumAsByte<TextureCompressionSettings> ExpectedCompressionSettings = TC_Default;

	UPROPERTY(EditAnywhere, Category = "SuffixRule")
	bool bExpectedSRGB = true;
};

/**
 * Checks texture naming against the project style guide:
 * - Every Texture2D must start with "T_".
 * - Its suffix must match a rule in SuffixRules, and the texture's compression and sRGB must match that rule.
 * - Normal maps (TC_Normalmap compression) must always end with "_N".
 */
UCLASS()
class UAGLSNamingValidator : public UEditorValidatorBase
{
	GENERATED_BODY()

protected:
	virtual bool CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject,
		FDataValidationContext& InContext) const override;

	virtual EDataValidationResult ValidateLoadedAsset_Implementation(const FAssetData& InAssetData,
		UObject* InAsset, FDataValidationContext& Context) override;

	/** Only assets inside these content folders are validated (e.g. "/Game/Game"). Editable in DefaultEditor.ini. */
	UPROPERTY(Config, EditAnywhere, Category = "Naming")
	TArray<FString> ValidatedPaths = { TEXT("/Game/Game") };
	
	/** Suffix → expected texture settings. Checked in order, first match wins, so put longer suffixes first. */
	UPROPERTY(Config, EditAnywhere, Category = "Naming")
	TArray<FTextureSuffixRule> SuffixRules =
	{
		{ TEXT("_D"),  TC_Default,   true  },	// Diffuse / albedo
		{ TEXT("_BC"), TC_Default,   true  },	// Base color
		{ TEXT("_N"),  TC_Normalmap, false },	// Normal
		{ TEXT("_M"),  TC_Masks,     false },	// Masks
	};
};
