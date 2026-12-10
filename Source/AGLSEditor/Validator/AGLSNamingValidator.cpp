// Copyright Tristan Letourneau. All Rights Reserved.

#include "AGLSNamingValidator.h"
#include "Engine/Texture2D.h"
#include "Logging/TokenizedMessage.h"

#define LOCTEXT_NAMESPACE "AGLSNamingValidator"

bool UAGLSNamingValidator::CanValidateAsset_Implementation(const FAssetData& InAssetData, UObject* InObject,
                                                           FDataValidationContext& InContext) const
{
	if (!InAssetData.IsInstanceOf(UTexture2D::StaticClass()))
	{
		return false;
	}

	const FString PackagePath = InAssetData.PackagePath.ToString();
	for (const FString& Path : ValidatedPaths)
	{
		// Match the folder itself or anything below it, but not "/Game/GameplayStuff" for "/Game/Game".
		if (PackagePath == Path || PackagePath.StartsWith(Path + TEXT("/")))
		{
			return true;
		}
	}

	return false;
}

EDataValidationResult UAGLSNamingValidator::ValidateLoadedAsset_Implementation(const FAssetData& InAssetData,
	UObject* InAsset, FDataValidationContext& Context)
{
	// Check if it's a texture asset
	const UTexture2D* Texture = Cast<UTexture2D>(InAsset);
	if (!Texture)
	{
		return EDataValidationResult::NotValidated;
	}

	// Verify the texture asset name
	const FString Name = InAssetData.AssetName.ToString();
	TArray<FText> Problems;

	if (!Name.StartsWith(TEXT("T_"), ESearchCase::CaseSensitive))
		Problems.Add(LOCTEXT("MissingPrefix", "Missing T_ prefix"));
	
	const FTextureSuffixRule* MatchedRule = nullptr;
	for (const FTextureSuffixRule& Rule : SuffixRules)
	{
		if (Name.EndsWith(Rule.Suffix, ESearchCase::CaseSensitive))
		{
			MatchedRule = &Rule;
			break;
		}
	}
	
	if (MatchedRule)
	{
		if (Texture->CompressionSettings != MatchedRule->ExpectedCompressionSettings)
		{
			const FText ExpectedName = UEnum::GetDisplayValueAsText(MatchedRule->ExpectedCompressionSettings.GetValue());
			Problems.Add(FText::Format(LOCTEXT("WrongCompression", "{0} should use {1} compression"),
				FText::FromString(MatchedRule->Suffix), ExpectedName));
		}

		if (Texture->SRGB != MatchedRule->bExpectedSRGB)
			Problems.Add(MatchedRule->bExpectedSRGB
				? LOCTEXT("SRGBShouldBeOn", "sRGB should be on")
				: LOCTEXT("SRGBShouldBeOff", "sRGB should be off"));
	}

	if (Texture->CompressionSettings == TC_Normalmap && !Name.EndsWith(TEXT("_N"), ESearchCase::CaseSensitive))
		Problems.Add(LOCTEXT("MissingSuffix", "Normal map without _N suffix"));
	if (Texture->CompressionSettings == TC_Masks && !Name.EndsWith(TEXT("_M"), ESearchCase::CaseSensitive))
		Problems.Add(LOCTEXT("MissingMaskSuffix", "Masks without _M suffix"));
	// Color textures can use either _D or _BC, so one check accepts both
	if (Texture->CompressionSettings == TC_Default && Texture->SRGB
		&& !Name.EndsWith(TEXT("_D"), ESearchCase::CaseSensitive)
		&& !Name.EndsWith(TEXT("_BC"), ESearchCase::CaseSensitive))
		Problems.Add(LOCTEXT("MissingColorSuffix", "Color texture without _D or _BC suffix"));

	// Report all problems in one line, with a clickable link to the asset
	if (!Problems.IsEmpty())
	{
		// AssetMessage creates the line and adds the asset link token, then we add the text token ourselves
		TSharedRef<FTokenizedMessage> Message = AssetMessage(InAssetData, EMessageSeverity::Error);
		Message->AddToken(FTextToken::Create(FText::Join(FText::FromString(TEXT(" · ")), Problems)));
		return EDataValidationResult::Invalid;
	}

	AssetPasses(InAsset);
	return EDataValidationResult::Valid;
}

#undef LOCTEXT_NAMESPACE
