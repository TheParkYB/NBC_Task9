#include "CustomLibrary.h"

void FCustomLibrary::PrintString(const AActor* InWorldContextActor, const FString& InString, float InTimeToDisplay, FColor InColor)
{
	if (!IsValid(GEngine) || !IsValid(InWorldContextActor))
	{
		return;
	}

	if (const ENetMode NetMode = InWorldContextActor->GetNetMode(); NetMode == NM_Client || NetMode == NM_ListenServer)
	{
		if (InWorldContextActor->GetNetMode() == NM_Client || InWorldContextActor->GetNetMode() == NM_ListenServer)
		{
			//클라이언트 또는 리슨 서버는 GEngine으로 출력
			GEngine->AddOnScreenDebugMessage(-1, InTimeToDisplay, InColor, InString);
		}
		else
		{
			//데디케이티드 서버는 UE_LOG로 출력
			UE_LOG(LogTemp, Log, TEXT("%s"), *InString);
		}
	}
}

FString FCustomLibrary::GetNetModeString(const AActor* InWorldContextActor)
{
	FString NetModeString = TEXT("None");

	if (IsValid(InWorldContextActor))
	{
		if (const ENetMode NetMode = InWorldContextActor->GetNetMode(); NetMode == NM_Client)
		{
			NetModeString = TEXT("Client");
		}
		else
		{
			if (NetMode == NM_Standalone)
			{
				NetModeString = TEXT("StandAlone");
			}
			else
			{
				NetModeString = TEXT("Server");
			}
		}
	}
		
	return NetModeString;
}

FString FCustomLibrary::GetRoleString(const AActor* InActor)
{
	FString RoleString = TEXT("None");

	if (IsValid(InActor))
	{
		const FString LocalRoleString = UEnum::GetValueAsString(TEXT("Engine.ENetRole"), InActor->GetLocalRole());
		const FString RemoteRoleString = UEnum::GetValueAsString(TEXT("Engine.ENetRole"), InActor->GetRemoteRole());
			
		RoleString = FString::Printf(TEXT("%s / %s"), *LocalRoleString, *RemoteRoleString);
	}

	return RoleString;
}