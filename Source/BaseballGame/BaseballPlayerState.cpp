#include "BaseballPlayerState.h"
#include "Net/UnrealNetwork.h"

ABaseballPlayerState::ABaseballPlayerState()
{
	bReplicates = true;
	PlayerNameString = TEXT("None");
	CurrentGuessCount = 0;
}

void ABaseballPlayerState::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ThisClass, PlayerNameString);
	DOREPLIFETIME(ThisClass, CurrentGuessCount);
}

FString ABaseballPlayerState::GuessCountInfo()
{
	//형식 : "플레이어 이름 (현재 시도 횟수 / 최대 시도 횟수)";
	FString ReturnValue = PlayerNameString + TEXT(" (") + FString::FromInt(CurrentGuessCount) + TEXT(" / ") + FString::FromInt(MAX_GUESS_COUNT) + TEXT(")");
	return ReturnValue;
}
