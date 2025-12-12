// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "BattleBlaster/BP_TankShell.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

void EmptyLinkFunctionForGeneratedCodeBP_TankShell() {}

// ********** Begin Cross Module References ********************************************************
BATTLEBLASTER_API UClass* Z_Construct_UClass_ABP_TankShell();
BATTLEBLASTER_API UClass* Z_Construct_UClass_ABP_TankShell_NoRegister();
ENGINE_API UClass* Z_Construct_UClass_AActor();
UPackage* Z_Construct_UPackage__Script_BattleBlaster();
// ********** End Cross Module References **********************************************************

// ********** Begin Class ABP_TankShell ************************************************************
void ABP_TankShell::StaticRegisterNativesABP_TankShell()
{
}
FClassRegistrationInfo Z_Registration_Info_UClass_ABP_TankShell;
UClass* ABP_TankShell::GetPrivateStaticClass()
{
	using TClass = ABP_TankShell;
	if (!Z_Registration_Info_UClass_ABP_TankShell.InnerSingleton)
	{
		GetPrivateStaticClassBody(
			StaticPackage(),
			TEXT("BP_TankShell"),
			Z_Registration_Info_UClass_ABP_TankShell.InnerSingleton,
			StaticRegisterNativesABP_TankShell,
			sizeof(TClass),
			alignof(TClass),
			TClass::StaticClassFlags,
			TClass::StaticClassCastFlags(),
			TClass::StaticConfigName(),
			(UClass::ClassConstructorType)InternalConstructor<TClass>,
			(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
			UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
			&TClass::Super::StaticClass,
			&TClass::WithinClass::StaticClass
		);
	}
	return Z_Registration_Info_UClass_ABP_TankShell.InnerSingleton;
}
UClass* Z_Construct_UClass_ABP_TankShell_NoRegister()
{
	return ABP_TankShell::GetPrivateStaticClass();
}
struct Z_Construct_UClass_ABP_TankShell_Statics
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Class_MetaDataParams[] = {
		{ "IncludePath", "BP_TankShell.h" },
		{ "ModuleRelativePath", "BP_TankShell.h" },
	};
#endif // WITH_METADATA
	static UObject* (*const DependentSingletons[])();
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ABP_TankShell>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
};
UObject* (*const Z_Construct_UClass_ABP_TankShell_Statics::DependentSingletons[])() = {
	(UObject* (*)())Z_Construct_UClass_AActor,
	(UObject* (*)())Z_Construct_UPackage__Script_BattleBlaster,
};
static_assert(UE_ARRAY_COUNT(Z_Construct_UClass_ABP_TankShell_Statics::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams Z_Construct_UClass_ABP_TankShell_Statics::ClassParams = {
	&ABP_TankShell::StaticClass,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x009001A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(Z_Construct_UClass_ABP_TankShell_Statics::Class_MetaDataParams), Z_Construct_UClass_ABP_TankShell_Statics::Class_MetaDataParams)
};
UClass* Z_Construct_UClass_ABP_TankShell()
{
	if (!Z_Registration_Info_UClass_ABP_TankShell.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ABP_TankShell.OuterSingleton, Z_Construct_UClass_ABP_TankShell_Statics::ClassParams);
	}
	return Z_Registration_Info_UClass_ABP_TankShell.OuterSingleton;
}
DEFINE_VTABLE_PTR_HELPER_CTOR(ABP_TankShell);
ABP_TankShell::~ABP_TankShell() {}
// ********** End Class ABP_TankShell **************************************************************

// ********** Begin Registration *******************************************************************
struct Z_CompiledInDeferFile_FID_Users_kanna_h0c0yc0_Desktop_Unreal_Engine_Projects_Sep_14_2025_BattleBlasterStarterProject_Source_BattleBlaster_BP_TankShell_h__Script_BattleBlaster_Statics
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ABP_TankShell, ABP_TankShell::StaticClass, TEXT("ABP_TankShell"), &Z_Registration_Info_UClass_ABP_TankShell, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ABP_TankShell), 2055280141U) },
	};
};
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_Users_kanna_h0c0yc0_Desktop_Unreal_Engine_Projects_Sep_14_2025_BattleBlasterStarterProject_Source_BattleBlaster_BP_TankShell_h__Script_BattleBlaster_1628681100(TEXT("/Script/BattleBlaster"),
	Z_CompiledInDeferFile_FID_Users_kanna_h0c0yc0_Desktop_Unreal_Engine_Projects_Sep_14_2025_BattleBlasterStarterProject_Source_BattleBlaster_BP_TankShell_h__Script_BattleBlaster_Statics::ClassInfo, UE_ARRAY_COUNT(Z_CompiledInDeferFile_FID_Users_kanna_h0c0yc0_Desktop_Unreal_Engine_Projects_Sep_14_2025_BattleBlasterStarterProject_Source_BattleBlaster_BP_TankShell_h__Script_BattleBlaster_Statics::ClassInfo),
	nullptr, 0,
	nullptr, 0);
// ********** End Registration *********************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
