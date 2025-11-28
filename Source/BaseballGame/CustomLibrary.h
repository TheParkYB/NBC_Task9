#pragma once

#include "CoreMinimal.h"

class BASEBALLGAME_API FCustomLibrary
{
public:
	//클라이언트, 서버 여부에 따라 적절한 로그 출력을 한다.
	static void PrintString(const AActor* InWorldContextActor, const FString& InString, float InTimeToDisplay = 1.f, FColor InColor = FColor::Cyan);
	
	//지정한 액터를 통해 NetMode가 무엇인지 출력한다.
	static FString GetNetModeString(const AActor* InWorldContextActor);

	//해당 액터의 NetRole이 무엇인지 출력한다.
	static FString GetRoleString(const AActor* InActor);
};
